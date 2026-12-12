#ifndef C6_GEOMETRY_HPP
#define C6_GEOMETRY_HPP

#include <cstdint>
#include <iosfwd>

namespace c6 {

struct PlotCoord {
    std::int32_t x;
    std::int32_t y;

    [[nodiscard]] bool IsValid() const;

    bool operator==(const PlotCoord&) const = default;
};

struct Hexspace {
    [[nodiscard]] static std::int32_t Distance(std::int32_t dq, std::int32_t dr);
};

struct Map {
    [[nodiscard]] static std::int32_t GetPlotDistance(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
        std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);
    [[nodiscard]] static std::int32_t GetPlotDistance(
        PlotCoord first, PlotCoord second, std::int32_t width, std::int32_t height,
        bool wrap_x, bool wrap_y);

    [[nodiscard]] static PlotCoord GetAdjacentPlotCoord(
        std::int32_t x, std::int32_t y, std::int32_t direction,
        std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);
    [[nodiscard]] static PlotCoord GetAdjacentPlotCoord(
        PlotCoord origin, std::int32_t direction, std::int32_t width,
        std::int32_t height, bool wrap_x, bool wrap_y);
};

void geometry_command(std::istream& input, std::ostream& output);

}  // namespace c6

#endif
