#pragma once

#include <array>
#include <type_traits>

namespace GameCore {

template<class Scalar>
// Linux XP2 template TPlotCoord2.TPlotCoord2
// Linux XP2 template TPlotCoord2.operator=
struct TPlotCoord2 {
    Scalar x;
    Scalar y;

    // Linux XP2 template TPlotCoord2.data
    constexpr operator Scalar*() { return &x; }
    constexpr operator const Scalar*() const { return &x; }

    // Linux XP2 RVA 0x2c482f0
    void set(Scalar new_x, Scalar new_y) {
        x = new_x;
        y = new_y;
    }

    // Linux XP2 RVA 0x1fe29c0
    // Linux XP2 template TPlotCoord2.operator==
    bool operator==(const TPlotCoord2&) const = default;

    // Linux XP2 RVA 0x2127f00
    constexpr bool operator!=(const TPlotCoord2& rhs) const { return !(*this == rhs); }

    // Linux XP2 RVA 0x2d027b0
    TPlotCoord2& operator+=(const TPlotCoord2& rhs) {
        using Unsigned = std::make_unsigned_t<Scalar>;
        x = static_cast<Scalar>(Unsigned(x) + Unsigned(rhs.x));
        y = static_cast<Scalar>(Unsigned(y) + Unsigned(rhs.y));
        return *this;
    }

    // Linux XP2 RVA 0x2d03240
    [[nodiscard]] TPlotCoord2 operator-(TPlotCoord2 rhs) const {
        using Unsigned = std::make_unsigned_t<Scalar>;
        return {static_cast<Scalar>(Unsigned(x) - Unsigned(rhs.x)),
                static_cast<Scalar>(Unsigned(y) - Unsigned(rhs.y))};
    }
};

struct PlotCoord : TPlotCoord2<int> {
    enum RANGES : int { INVALID_COORD = -9999 };

    // Named constructors retain aggregate initialization for existing callers.
    // Linux XP2 RVA 0x1fcce90
    [[nodiscard]] static constexpr PlotCoord Default() { return {INVALID_COORD, INVALID_COORD}; }

    // Linux XP2 RVA 0x1fe6b30
    [[nodiscard]] static constexpr PlotCoord FromXY(int x, int y) {
        return {x, y};
    }

    // Linux XP2 RVA 0x1fe4d10
    [[nodiscard]] static constexpr PlotCoord Copy(const PlotCoord& source) {
        return {source.x, source.y};
    }

    // Linux XP2 RVA 0x2d084f0
    [[nodiscard]] static constexpr PlotCoord FromInt2(const std::array<int, 2>& pair) {
        return {pair[0], pair[1]};
    }

    // Linux XP2 RVA 0x1fe5510
    void SetInvalid() { *this = Default(); }

    // Linux XP2 RVA 0x1fe2340
    [[nodiscard]] bool IsValid() const { return x > Default().x && y > Default().y; }
};

static_assert(sizeof(PlotCoord) == 8);

} // namespace GameCore
