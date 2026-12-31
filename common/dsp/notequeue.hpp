// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstddef>

namespace SomeDSP {

/**
Adds a note event to `queue`, a `std::vector` with reserved room, without ever allocating. If
it's full, a note-on is ignored, but a note-off isn't lost: it cancels the note-on that is
still waiting, or `release(id)` ends the note right away.
*/
template<typename Queue, typename Note, typename Release>
inline void pushNoteEvent(Queue &queue, const Note &note, Release &&release)
{
  if (queue.size() < queue.capacity()) {
    queue.push_back(note);
    return;
  }
  if (note.isNoteOn) return;

  for (size_t i = queue.size(); i-- > 0;) {
    if (!queue[i].isNoteOn || queue[i].id != note.id) continue;
    queue.erase(queue.begin() + i);
    return;
  }
  release(note.id);
}

} // namespace SomeDSP
