#pragma once

#include <string>
#include <string_view>

#include "tui/graphic/widgets/widget.h"

namespace tui::detail {
std::wstring Sanitize(std::wstring text);
std::wstring_view TakeLine(std::wstring_view& text, int columns);
void DrawLine(int row, int column, int columns, std::wstring_view text);

/// @returns false if the area has no rows or columns.
bool ClearArea(Rect area);
}  // namespace tui::detail
