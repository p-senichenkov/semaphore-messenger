#include "tui/graphic/layouts/panel.h"

#include <stdexcept>

namespace tui {
Fixed::Fixed(Widget& widget, int extent) : Panel{widget, extent} {
    if (extent < 0) {
        throw std::invalid_argument{"A fixed panel cannot have a negative extent"};
    }
}
}  // namespace tui
