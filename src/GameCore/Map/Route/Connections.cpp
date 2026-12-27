#include "GameCore/Map/Route/Connections.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bceaf0
Route::Connections::Connections() : m_kBits(0) {}

// Linux XP2 RVA 0x2bd0d10
Route::Connections::Connections(GameCore::Map::Route::Connections::Bits kSource) : m_kBits(kSource) {}

// Linux XP2 RVA 0x2bceb00
void Route::Connections::SetConnection(GameCore::DirectionTypes eFromEdge, GameCore::DirectionTypes eToEdge) {
    const auto from = static_cast<int>(eFromEdge);
    const auto to = static_cast<int>(eToEdge);
    const auto base = 10 * from;
    const auto slot = to - (from < to);
    m_kBits |= static_cast<Bits>(3) << (base + 2 * slot);
}

// Linux XP2 RVA 0x2bceb20
void Route::Connections::SetBits(GameCore::Map::Route::Connections::Bits kBits) {
    m_kBits = kBits;
}

// Linux XP2 RVA 0x2bcea30
uint32 Route::Connections::GetLowBits() {
    return static_cast<uint32>(m_kBits);
}

// Linux XP2 RVA 0x2bcea20
uint32 Route::Connections::GetHighBits() {
    return static_cast<uint32>(m_kBits >> 32);
}

} // namespace GameCore::Map
