#ifndef C6_GEOMETRY_HPP
#define C6_GEOMETRY_HPP

#include <cstdint>
#include <functional>
#include <iosfwd>
#include <vector>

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
    // Only plot identity and location are needed for geometry.
    struct Plot {
        std::int32_t index;
        PlotCoord location;
    };
    using Visitor = std::function<void(const Plot*)>;

    Map(std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);

    [[nodiscard]] bool IsWrapX() const;
    [[nodiscard]] bool IsWrapY() const;
    [[nodiscard]] std::int32_t GetGridWidth() const;
    [[nodiscard]] std::int32_t GetGridHeight() const;
    [[nodiscard]] std::uint32_t GetPlotCount() const;
    [[nodiscard]] bool IsPlot(std::uint32_t index) const;
    [[nodiscard]] bool IsPlot(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] bool IsPlot(PlotCoord coord) const;
    // These conversions do not check bounds or normalize coordinates.
    [[nodiscard]] std::int32_t GetPlotIndex(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] std::int32_t GetPlotIndex(PlotCoord coord) const;
    [[nodiscard]] PlotCoord GetPlotXY(std::int32_t index) const;

    [[nodiscard]] const Plot* GetPlot(std::int32_t index) const;
    [[nodiscard]] const Plot* GetPlot(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlot(PlotCoord coord) const;
    [[nodiscard]] const Plot* GetPlotAtHex(std::int32_t q, std::int32_t r) const;
    [[nodiscard]] const Plot* GetPlotFromDelta(
        PlotCoord origin, std::int32_t dq, std::int32_t dr) const;
    [[nodiscard]] const Plot* GetPlotFromDeltaWithRangeCheck(
        PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range) const;
    // Delta-to-index queries reject seam crossings even on a wrapping map.
    [[nodiscard]] std::int32_t GetPlotIndexFromDelta(
        PlotCoord origin, std::int32_t dq, std::int32_t dr) const;
    [[nodiscard]] std::int32_t GetPlotIndexFromDeltaWithRangeCheck(
        PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range) const;

    [[nodiscard]] const Plot* GetAdjacentPlot(
        std::int32_t x, std::int32_t y, std::int32_t direction) const;
    [[nodiscard]] const Plot* GetAdjacentPlot(PlotCoord origin, std::int32_t direction) const;
    [[nodiscard]] PlotCoord GetAdjacentPlotLocation(PlotCoord origin, std::int32_t direction) const;
    [[nodiscard]] std::int32_t GetAdjacentPlotIndex(std::int32_t index, std::int32_t direction) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(PlotCoord first, PlotCoord second) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(std::int32_t first, std::int32_t second) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2) const;
    [[nodiscard]] std::int32_t GetPlotDistance(std::int32_t first, std::int32_t second) const;

    void IterateNeighbors(std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateRing(std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(
        std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;

    [[nodiscard]] static std::int32_t WrapCoordDifference(
        std::int32_t delta, std::uint32_t size, bool wrap);
    [[nodiscard]] static PlotCoord GetPlotDelta(
        PlotCoord first, PlotCoord second, std::int32_t width, std::int32_t height,
        bool wrap_x, bool wrap_y);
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
private:
    std::int32_t width_;
    std::int32_t height_;
    bool wrap_x_;
    bool wrap_y_;
    std::vector<Plot> plots_;
};

void geometry_command(std::istream& input, std::ostream& output);

}  // namespace c6

#endif
