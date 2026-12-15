#include "GameEffects/UnitGoodyHutReference.hpp"
#include "GameEffects/GameEventHandler.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23de160
UnitGoodyHutReference::UnitGoodyHutReference() : Unit(nullptr), eGoodyHut{-1} {}

// Linux XP2 RVA 0x23de170
UnitGoodyHutReference::UnitGoodyHutReference(UnitReference unit, GameCore::GoodyHutTypes goody)
    : Unit(unit), eGoodyHut(goody) {}

// Linux XP2 RVA 0x23de180
bool UnitGoodyHutReference::operator==(const UnitGoodyHutReference& other) const = default;

// Linux XP2 RVA 0x23de1a0
bool UnitGoodyHutReference::operator<(const UnitGoodyHutReference& other) const {
    return Simulation::Modifiers::Events::UnitComponentLess(Unit, other.Unit) && eGoodyHut < other.eGoodyHut;
}

// Linux XP2 RVA 0x242f330
UnitGoodyHutReference UnitGoodyHutReference::Create(GameCore::Unit::Instance* unit, GameCore::GoodyHutTypes goody) {
    return {unit, goody};
}

} // namespace GameEffects
