#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
namespace GameCore::Map {
inline Route::Connections::Connections() : m_kBits(0) {}
}
namespace GameCore::Map {
inline Route::Connections::Connections(GameCore::Map::Route::Connections::Bits kSource) : m_kBits(kSource) {}
}
namespace GameCore::Map {
inline void Route::Connections::SetConnection(GameCore::DirectionTypes eFromEdge, GameCore::DirectionTypes eToEdge) {
    const auto from = static_cast<int>(eFromEdge);
    const auto to = static_cast<int>(eToEdge);
    const auto base = 10 * from;
    const auto slot = to - (from < to);
    m_kBits |= static_cast<Bits>(3) << (base + 2 * slot);
}
}
namespace GameCore::Map {
inline void Route::Connections::SetBits(GameCore::Map::Route::Connections::Bits kBits) {
    m_kBits = kBits;
}
}
namespace GameCore::Map {
inline uint32 Route::Connections::GetLowBits() {
    return static_cast<uint32>(m_kBits);
}
}
namespace GameCore::Map {
inline uint32 Route::Connections::GetHighBits() {
    return static_cast<uint32>(m_kBits >> 32);
}
}
