#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include <cassert>

int main() {
    using namespace GameCore;
    const Requirements::Results result;
    assert(!result.MeetsRequirements && !result.FullFailure && !result.bInProgress);
    assert(result.NeededBuilding == BuildingTypes::NO_BUILDING);
    assert(result.NeededMissingBuilding == BuildingTypes::NO_BUILDING);
    assert(result.NeededDistrict == DistrictTypes::NO_DISTRICT);
    assert(result.NeededAdjacentDistrict == DistrictTypes::NO_DISTRICT);
    assert(result.NeededTech == TechTypes::NO_TECH && result.NeededCivic == CivicTypes::NO_CIVIC);
    assert(result.NeededGold.GetRaw() == 0 && result.NeededPopulation == 0);
    assert(result.NeedsMilitaryUnitWithinXTiles == -1);
    assert(result.NeedsOnOrAdjacentFeatureType == FeatureTypes::NO_FEATURE);
    assert(result.NeedsCityGreatWorkObjectType == GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE);
    assert(!result.NeedsMilitaryUnit && !result.NeedsNoMilitaryUnit);
    assert(!result.NeedsUnitName && !result.NeedsUnitCanGainExperience);
}
