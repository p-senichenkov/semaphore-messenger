#pragma once

#include <optional>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class Panel {
public:
    Widget const& Content() const {
        return widget_;
    }

    std::optional<int> Extent() const {
        return extent_;
    }

protected:
    Panel(Widget& widget, std::optional<int> extent) : widget_{widget}, extent_{extent} {}

private:
    Widget const& widget_;
    std::optional<int> extent_;
};

class Fixed : public Panel {
public:
    Fixed(Widget& widget, int extent);
};

class Span : public Panel {
public:
    explicit Span(Widget& widget) : Panel{widget, std::nullopt} {}
};
}  // namespace tui
