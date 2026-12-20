#include "GameEffects/UnitGoodyHutReference.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/GameEventHandler.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23de160
UnitGoodyHutReference::UnitGoodyHutReference()
    : Unit(nullptr), eGoodyHut{-1} {}

// Linux XP2 RVA 0x242f330
GameEffects::UnitGoodyHutReference UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes goody) {
    return {unit, goody};
}

} // namespace GameEffects
