#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class UnitContainer {
protected:
    UnitContainer() = default;
public:
    // XP2 declaration 0x2a4e240
    ~UnitContainer();
    // XP2 declaration 0x2a4e2d0
    UnitContainer(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4e350
    GameCore::Map::UnitContainer & operator=(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4ebe0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int m_uiWidth;  // 0x0
    unsigned int m_uiHeight;  // 0x4
    xp2::Type<"GameCore::Map::ComponentIDFixedVector"> m_kEmpty;  // 0x8
    GameCore::Map::SparseComponentIDGridVector m_aLayers;  // 0x70
    GameCore::Map::ComponentIDFixedVectorAllocator m_kAllocator;  // 0x88
};

} // namespace xp2::GameCore::Map
