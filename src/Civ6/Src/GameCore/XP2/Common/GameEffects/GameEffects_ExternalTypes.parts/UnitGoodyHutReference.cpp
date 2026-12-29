#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "au/GameEffects/UnitGoodyHutReference.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x23de160
UnitGoodyHutReference::UnitGoodyHutReference()
    : Unit(nullptr), eGoodyHut(static_cast<decltype(eGoodyHut)>(-1)) {}

// Linux XP2 RVA 0x23de170
UnitGoodyHutReference::UnitGoodyHutReference(UnitReference unit, GameCore::GoodyHutTypes goody)
    : Unit(unit), eGoodyHut(goody) {}

// Linux XP2 RVA 0x23de180
bool UnitGoodyHutReference::operator==(const UnitGoodyHutReference& other) const {
    return other.Unit == Unit && other.eGoodyHut == eGoodyHut;
}

// Linux XP2 RVA 0x242f330
GameEffects::UnitGoodyHutReference UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes goody) {
    return {unit, goody};
}

template<class T>
bool ComponentID_LessThan(const T* a, const T* b);

template<>
bool ComponentID_LessThan(const GameCore::Unit::Instance* a, const GameCore::Unit::Instance* b);

// Linux XP2 RVA 0x23de1a0
bool UnitGoodyHutReference::operator<(const GameEffects::UnitGoodyHutReference & other) const {
    return ComponentID_LessThan(Unit, other.Unit) && eGoodyHut < other.eGoodyHut;
}

} // namespace GameEffects
