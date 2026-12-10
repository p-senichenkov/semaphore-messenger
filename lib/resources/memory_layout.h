#pragma once

#include "lib/messages/control_area.h"
#include "lib/messages/user_text.h"

namespace messenger {
namespace detail {
constexpr static UserTextMsg kUninitalizedMessage{.payload = "DEADBEEF"};
}

// The exact shared memory layout
struct MemoryLayout {
    // A single byte for "highest-priority" control signals, that should bypass synchronization
    EControlArea control_area = EControlArea::kNone;
    // Two uni-directional message buffers
    UserTextMsg msg_places[2] = {detail::kUninitalizedMessage, detail::kUninitalizedMessage};
};

}  // namespace messenger
