#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class UnitGoodyHutReference {
public:
    // XP2 declaration 0x23de160
    UnitGoodyHutReference();
    // XP2 declaration 0x23de170
    UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x23de180
    bool operator==(const GameEffects::UnitGoodyHutReference & other) const;
    // XP2 declaration 0x23de1a0
    bool operator<(const GameEffects::UnitGoodyHutReference & other) const;
    // XP2 declaration 0x242f330
    static GameEffects::UnitGoodyHutReference Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility);
private:
    GameEffects::UnitReference Unit;  // 0x0
    GameCore::GoodyHutTypes eGoodyHut;  // 0x8
};

} // namespace xp2::GameEffects
