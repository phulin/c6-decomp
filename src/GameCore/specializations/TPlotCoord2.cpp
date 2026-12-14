// XP2 GameCore::TPlotCoord2
// Original specialization sites, retained for comparison with the shared template.

// GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const
// include/c6/geometry.hpp
// // Linux XP2 RVA 0x1fe29c0
//     bool operator==(const PlotCoord&) const = default;

// GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const
// include/c6/geometry.hpp
// // Linux XP2 RVA 0x2127f00
//     constexpr bool operator!=(const PlotCoord& rhs) const { return !(*this == rhs); }

// GameCore::TPlotCoord2<int>::set(int, int)
// src/c6/geometry.cpp
// // Linux XP2 RVA 0x2c482f0
// void PlotCoord::set(int32_t new_x, int32_t new_y) {
//     x = new_x;
//     y = new_y;
// }

// GameCore::TPlotCoord2<int>::operator+=(GameCore::TPlotCoord2<int> const&)
// src/c6/geometry.cpp
// // Linux XP2 RVA 0x2d027b0
// PlotCoord& PlotCoord::operator+=(const PlotCoord& rhs) {
//     x = add(x, rhs.x);
//     y = add(y, rhs.y);
//     return *this;
// }

// GameCore::TPlotCoord2<int>::operator-(GameCore::TPlotCoord2<int>) const
// src/c6/geometry.cpp
// // Linux XP2 RVA 0x2d03240
// PlotCoord PlotCoord::operator-(PlotCoord rhs) const {
//     return {subtract(x, rhs.x), subtract(y, rhs.y)};
// }
