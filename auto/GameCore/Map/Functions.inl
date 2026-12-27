#pragma once
#include "GameCore/Map/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Map/FloatCoord.hpp"
namespace GameCore::Map {
inline float HexMagnitudeSq(const GameCore::PlotCoord& p) {
    const float x = static_cast<float>(p.x) + static_cast<float>(p.y) * 0.5f;
    return 3.0f * x * x + 2.25f * static_cast<float>(p.y) * static_cast<float>(p.y);
}
}
namespace GameCore::Map {
inline float HexDotProduct(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float aX = static_cast<float>(a.x) + static_cast<float>(a.y) * 0.5f;
    const float scaledAX = 3.0f * aX;
    const float bX = static_cast<float>(b.x) + static_cast<float>(b.y) * 0.5f;
    const float dot = scaledAX * bX;
    return dot + 2.25f * static_cast<float>(a.y) * static_cast<float>(b.y);
}
}
namespace GameCore::Map {
inline int orientation(const FloatCoord& a, const FloatCoord& b, const GameCore::PlotCoord& c) {
    const GameCore::FixedPoint orient =
        (b.x * 2 + b.y - a.x * 2 - a.y) * (GameCore::FixedPoint(c.y) - b.y) -
        (GameCore::FixedPoint(2 * c.x + c.y) - b.x * 2 - b.y) * (b.y - a.y);
    if (orient == GameCore::FixedPoint(0)) return 0;
    return orient < GameCore::FixedPoint(0) ? 1 : 2;
}
}
namespace GameCore::Map {
inline int orientation(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b, const FloatCoord& c) {
    const GameCore::FixedPoint orient =
        GameCore::FixedPoint(2 * b.x + b.y - 2 * a.x - a.y) *
            (c.y - GameCore::FixedPoint(b.y)) -
        (c.x * 2 + c.y - GameCore::FixedPoint(2 * b.x) - GameCore::FixedPoint(b.y)) *
            GameCore::FixedPoint(b.y - a.y);
    if (orient == GameCore::FixedPoint(0.0f)) return 0;
    return orient < GameCore::FixedPoint(0) ? 1 : 2;
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint Cross(const FloatCoord& a, const GameCore::PlotCoord& b) {
    const GameCore::FixedPoint two(2);
    return (a.x * two + a.y) * GameCore::FixedPoint(b.y) -
           a.y * GameCore::FixedPoint(static_cast<float>(b.x) * 2.0f + static_cast<float>(b.y));
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint Cross(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float projectedA = static_cast<float>(a.x) * 2.0f + static_cast<float>(a.y);
    const float bY = static_cast<float>(b.y);
    return GameCore::FixedPoint(projectedA * static_cast<float>(b.y) -
                                static_cast<float>(a.y) * (static_cast<float>(b.x) * 2.0f + bY));
}
}
namespace GameCore::Map {
inline void ClearPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer) {
    SetPlayerStartPositionConfig(ePlayer, -1);
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord operator-(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    return {a.x - b.x, a.y - b.y};
}
}
