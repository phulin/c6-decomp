#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameEffects/GreatPersonIndividualReference.hpp"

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

// Linux XP2 RVA 0x23de260
bool GreatPersonIndividualReference::operator==(const GameEffects::GreatPersonIndividualReference & other) const {
    return Unit == other.Unit && eGreatPersonIndividual == other.eGreatPersonIndividual;
}

// Linux XP2 RVA 0x23de280
bool GreatPersonIndividualReference::operator<(const GameEffects::GreatPersonIndividualReference & other) const {
    return ComponentID_LessThan(Unit, other.Unit) && eGreatPersonIndividual < other.eGreatPersonIndividual;
}

} // namespace GameEffects
