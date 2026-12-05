#pragma once

#include <type_traits>

namespace messenger::util {
template <typename E>
    requires std::is_enum_v<E>
bool constexpr IsFlagSet(E value, E flag) noexcept {
    using Underlying = std::underlying_type_t<E>;
    return static_cast<Underlying>(value) & static_cast<Underlying>(flag);
}

template <typename E>
    requires std::is_enum_v<E>
void constexpr SetFlags(E& value, E flags) noexcept {
    using Underlying = std::underlying_type_t<E>;
    value = static_cast<E>(static_cast<Underlying>(value) | static_cast<Underlying>(flags));
}
}  // namespace messenger::util
