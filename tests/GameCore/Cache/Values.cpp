#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"

#include <cassert>

namespace {
struct Identity : GameCore::Cache::City::CulturalIdentity {
    Identity() : GameCore::Cache::City::CulturalIdentity(nullptr) {}
    using GameCore::Cache::City::CulturalIdentity::m_kValues;
};

struct Culture : GameCore::Cache::City::Culture {
    Culture() : GameCore::Cache::City::Culture(nullptr) {}
    using GameCore::Cache::City::Culture::m_kValues;
};

struct Growth : GameCore::Cache::City::Growth {
    Growth() : GameCore::Cache::City::Growth(nullptr) {}
    using GameCore::Cache::City::Growth::m_kValues;
};
}

template class FixedPointT<8>;

int main() {
    Identity identity;
    auto& i = identity.m_kValues;
    i.m_xLoyalty.SetRaw(24576);
    i.m_xMaxLoyalty.SetRaw(25600);
    i.m_xLoyaltyPerTurn.SetRaw(-167);
    i.m_xIdentityPerTurnFromOwnership.SetRaw(82);
    i.m_xIdentityPerTurnFromOriginalOwnership.SetRaw(-4);
    i.m_xIdentityPerTurnFromOwnershipBeforeOccupation.SetRaw(27);
    assert(identity.GetLoyalty().GetRaw() == 24576);
    assert(identity.GetMaxLoyalty().GetRaw() == 25600);
    assert(identity.GetLoyaltyPerTurn().GetRaw() == -167);
    assert(identity.GetIdentityPerTurnFromOwnership().GetRaw() == 82);
    assert(identity.GetIdentityPerTurnFromOriginalOwnership().GetRaw() == -4);
    assert(identity.GetIdentityPerTurnFromOwnershipBeforeOccupation().GetRaw() == 27);
    assert(identity.GetIdentityPerTurnFromNearbyOwnedCities().GetRaw() == 0);
    assert(identity.GetIdentityPerTurnFromNearbyForeignCities().GetRaw() == 0);
    assert(&identity.GetCityIdentityPressures() == &i.m_aCityIdentityPressures);
    assert(&identity.GetGreatWorkIdentityPressures() == &i.m_aGreatWorkIdentityPressures);
    assert(&identity.GetGovernorIdentityPressures() == &i.m_aGovernorIdentityPressures);
    assert(&identity.GetPlayerIdentitiesInCity() == &i.m_aPlayerIdentitiesPresent);

    Culture culture;
    auto& c = culture.m_kValues.m_kVariants;
    c.m_xCurrentCulture.SetRaw(257);
    c.m_xCultureYield.SetRaw(-129);
    assert(culture.GetCurrentCulture().GetRaw() == 257);
    assert(culture.GetCultureYield().GetRaw() == -129);

    Growth growth;
    auto& g = growth.m_kValues.m_kVariants;
    g.m_xFood.SetRaw(801);
    g.m_xFoodSurplus.SetRaw(-31);
    g.m_xHappinessGrowthModifier.SetRaw(193);
    g.m_xOtherGrowthModifier.SetRaw(-11);
    g.m_xLoyaltyGrowthModifier.SetRaw(89);
    g.m_xOccupationGrowthModifier.SetRaw(-4);
    g.m_xHousingGrowthModifier.SetRaw(191);
    g.m_xOverallGrowthModifier.SetRaw(211);
    g.m_xHappinessNonFoodYieldModifier.SetRaw(127);
    assert(growth.GetFood().GetRaw() == 801);
    assert(growth.GetFoodSurplus().GetRaw() == -31);
    assert(growth.GetHappinessGrowthModifier().GetRaw() == 193);
    assert(growth.GetOtherGrowthModifier().GetRaw() == -11);
    assert(growth.GetLoyaltyGrowthModifier().GetRaw() == 89);
    assert(growth.GetOccupationGrowthModifier().GetRaw() == -4);
    assert(growth.GetHousingGrowthModifier().GetRaw() == 191);
    assert(growth.GetOverallGrowthModifier().GetRaw() == 211);
    assert(growth.GetHappinessNonFoodYieldModifier().GetRaw() == 127);
}
