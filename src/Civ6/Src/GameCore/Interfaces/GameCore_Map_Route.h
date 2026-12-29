#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map::Route {

class Connections {
    using Bits = uint64;
    enum class RouteBits : uint { RouteExists = 1, RouteActive = 2, RouteBitsCount = 2, RouteBitsMask = 3, };
    enum class DirectionBits : uint { DirectionBitsCount = 10, };
    enum class TerminationBits : uint { TerminationEdge = 60, TerminationActive = 63, };
protected:
    GameCore::Map::Route::Connections::Bits m_kBits;
public:
    // XP2 declaration 0x2bceaf0
    Connections();
    // XP2 declaration 0x2bd0d10
    Connections(GameCore::Map::Route::Connections::Bits kSource);
    Connections(uint32, uint32);
    Connections(const GameCore::Map::Route::Connections &);
    bool IsTermination() const;
    GameCore::DirectionTypes GetIsTerminationEdge() const;
    GameCore::Map::Route::Connections::RouteBits GetConnection(GameCore::DirectionTypes, GameCore::DirectionTypes) const;
    // XP2 declaration 0x2bceb00
    void SetConnection(GameCore::DirectionTypes eFromEdge, GameCore::DirectionTypes eToEdge);
    GameCore::Map::Route::Connections::Bits GetBits() const;
    // XP2 declaration 0x2bceb20
    void SetBits(GameCore::Map::Route::Connections::Bits kBits);
    void SetBits(uint32, uint32);
    // XP2 declaration 0x2bcea30
    uint32 GetLowBits();
    // XP2 declaration 0x2bcea20
    uint32 GetHighBits();
};

} // namespace GameCore::Map::Route

namespace GameCore::Map::Route::Properties {

enum Types { Type = -753727512, ExplicitConnections = 1252830487, };

} // namespace GameCore::Map::Route::Properties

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
