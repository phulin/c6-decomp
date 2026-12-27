#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/GoodyHutTypes.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects {

struct UnitGoodyHutReference {
    GameEffects::UnitReference Unit;
    GameCore::GoodyHutTypes eGoodyHut;
    // XP2 declaration 0x23de160
    UnitGoodyHutReference();
    // XP2 declaration 0x23de170
    UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x242f330
    static GameEffects::UnitGoodyHutReference Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility);
    // XP2 declaration 0x23de180
    bool operator==(const GameEffects::UnitGoodyHutReference & other) const;
    // XP2 declaration 0x23de1a0
    bool operator<(const GameEffects::UnitGoodyHutReference & other) const;
};

} // namespace GameEffects
