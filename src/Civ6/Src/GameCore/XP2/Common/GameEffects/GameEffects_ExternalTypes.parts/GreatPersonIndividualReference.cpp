#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "au/GameEffects/GreatPersonIndividualReference.cpp.h"

namespace GameEffects {

template<class T>
bool ComponentID_LessThan(const T* a, const T* b);

// Linux XP2 RVA 0x242e6e0
template<>
bool ComponentID_LessThan(const GameCore::Unit::Instance* a, const GameCore::Unit::Instance* b) {
    if (!a || !b) return !a && b;
    const auto first = a->GetComponentID();
    return first < b->GetComponentID();
}

// Linux XP2 RVA 0x23de240
GreatPersonIndividualReference::GreatPersonIndividualReference()
    : Unit(nullptr), eGreatPersonIndividual(GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL) {}

// Linux XP2 RVA 0x23de250
GreatPersonIndividualReference::GreatPersonIndividualReference(
    UnitReference unit, GameCore::GreatPersonIndividualTypes individual)
    : Unit(unit), eGreatPersonIndividual(individual) {}

// Linux XP2 RVA 0x23de260
bool GreatPersonIndividualReference::operator==(const GameEffects::GreatPersonIndividualReference & other) const {
    return other.Unit == Unit && other.eGreatPersonIndividual == eGreatPersonIndividual;
}

// Linux XP2 RVA 0x23de280
bool GreatPersonIndividualReference::operator<(const GameEffects::GreatPersonIndividualReference & other) const {
    return ComponentID_LessThan(Unit, other.Unit) && eGreatPersonIndividual < other.eGreatPersonIndividual;
}

} // namespace GameEffects
