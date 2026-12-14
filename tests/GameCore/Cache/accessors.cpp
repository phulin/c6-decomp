#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"

#include <limits>
#include <stdexcept>

namespace {
using namespace GameCore::Cache;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Growth : City::Growth {
    using City::Growth::Growth;
    using City::Growth::m_kValues;
};

struct Culture : City::Culture {
    using City::Culture::Culture;
    using City::Culture::m_kValues;
};

struct RockBand : Unit::RockBand {
    using Unit::RockBand::RockBand;
    using Unit::RockBand::m_Variants;
};

void growth() {
    Growth cache(nullptr);
    auto& fields = cache.m_kValues.m_kVariants;
    check(cache.GetCity() == nullptr, "growth parent");
    check(fields.m_xFoodSurplus.raw == 0, "m_xFoodSurplus");
    check(fields.m_xHousingGrowthModifier.raw == 0, "m_xHousingGrowthModifier");
    check(fields.m_xHappinessGrowthModifier.raw == 0, "m_xHappinessGrowthModifier");
    check(fields.m_xOtherGrowthModifier.raw == 0, "m_xOtherGrowthModifier");
    check(fields.m_xOccupationGrowthModifier.raw == 0, "m_xOccupationGrowthModifier");
    check(fields.m_xLoyaltyGrowthModifier.raw == 0, "m_xLoyaltyGrowthModifier");
    check(fields.m_xOverallGrowthModifier.raw == 0, "m_xOverallGrowthModifier");
    check(fields.m_xHappinessNonFoodYieldModifier.raw == 0, "m_xHappinessNonFoodYieldModifier");
    check(fields.m_xFood.raw == 0, "m_xFood");

    fields.m_iTurnsUntilGrowth = std::numeric_limits<int>::min();
    fields.m_iTurnsUntilStarvation = std::numeric_limits<int>::max();
    fields.m_iHousing = -10;
    fields.m_iHousingFromWater = -9;
    fields.m_iHousingFromBuildings = -8;
    fields.m_iHousingFromImprovements = -7;
    fields.m_iHousingFromDistricts = -6;
    fields.m_iHousingFromCivics = -5;
    fields.m_iHousingFromGreatPeople = -4;
    fields.m_iHousingFromStartingEra = -3;
    fields.m_iHousingFromGreatWorks = -2;
    fields.m_iAmenitiesNeeded = -1;
    fields.m_iAmenities = 0;
    fields.m_iAmenitiesFromLuxuries = 1;
    fields.m_iAmenitiesFromEntertainment = 2;
    fields.m_iAmenitiesFromCivics = 3;
    fields.m_iAmenitiesFromGreatPeople = 4;
    fields.m_iAmenitiesFromCityStates = 5;
    fields.m_iAmenitiesFromReligion = 6;
    fields.m_iAmenitiesFromNationalParks = 7;
    fields.m_iAmenitiesFromStartingEra = 8;
    fields.m_iAmenitiesFromImprovements = 9;
    fields.m_iAmenitiesLostFromWarWeariness = 10;
    fields.m_iAmenitiesLostFromBankruptcy = 11;
    fields.m_iAmenitiesFromGovernors = 12;
    fields.m_iAmenitiesFromDistricts = 13;
    fields.m_iAmenitiesFromNaturalWonders = 14;
    fields.m_iAmenitiesFromTraits = 15;
    fields.m_eHappiness = static_cast<GameCore::HappinessTypes>(-1);
    fields.m_iGrowthThreshold = 17;

    check(cache.GetTurnsUntilGrowth() == std::numeric_limits<int>::min(), "GetTurnsUntilGrowth");
    check(cache.GetTurnsUntilStarvation() == std::numeric_limits<int>::max(), "GetTurnsUntilStarvation");
    check(cache.GetHousing() == -10, "GetHousing");
    check(cache.GetHousingFromWater() == -9, "GetHousingFromWater");
    check(cache.GetHousingFromBuildings() == -8, "GetHousingFromBuildings");
    check(cache.GetHousingFromImprovements() == -7, "GetHousingFromImprovements");
    check(cache.GetHousingFromDistricts() == -6, "GetHousingFromDistricts");
    check(cache.GetHousingFromCivics() == -5, "GetHousingFromCivics");
    check(cache.GetHousingFromGreatPeople() == -4, "GetHousingFromGreatPeople");
    check(cache.GetHousingFromStartingEra() == -3, "GetHousingFromStartingEra");
    check(cache.GetHousingFromGreatWorks() == -2, "GetHousingFromGreatWorks");
    check(cache.GetAmenitiesNeeded() == -1, "GetAmenitiesNeeded");
    check(cache.GetAmenities() == 0, "GetAmenities");
    check(cache.GetAmenitiesFromLuxuries() == 1, "GetAmenitiesFromLuxuries");
    check(cache.GetAmenitiesFromEntertainment() == 2, "GetAmenitiesFromEntertainment");
    check(cache.GetAmenitiesFromCivics() == 3, "GetAmenitiesFromCivics");
    check(cache.GetAmenitiesFromGreatPeople() == 4, "GetAmenitiesFromGreatPeople");
    check(cache.GetAmenitiesFromCityStates() == 5, "GetAmenitiesFromCityStates");
    check(cache.GetAmenitiesFromReligion() == 6, "GetAmenitiesFromReligion");
    check(cache.GetAmenitiesFromNationalParks() == 7, "GetAmenitiesFromNationalParks");
    check(cache.GetAmenitiesFromStartingEra() == 8, "GetAmenitiesFromStartingEra");
    check(cache.GetAmenitiesFromImprovements() == 9, "GetAmenitiesFromImprovements");
    check(cache.GetAmenitiesLostFromWarWeariness() == 10, "GetAmenitiesLostFromWarWeariness");
    check(cache.GetAmenitiesLostFromBankruptcy() == 11, "GetAmenitiesLostFromBankruptcy");
    check(cache.GetAmenitiesFromGovernors() == 12, "GetAmenitiesFromGovernors");
    check(cache.GetAmenitiesFromDistricts() == 13, "GetAmenitiesFromDistricts");
    check(cache.GetAmenitiesFromNaturalWonders() == 14, "GetAmenitiesFromNaturalWonders");
    check(cache.GetAmenitiesFromTraits() == 15, "GetAmenitiesFromTraits");
    check(cache.GetHappiness() == static_cast<GameCore::HappinessTypes>(-1), "GetHappiness");
    check(cache.GetGrowthThreshold() == 17, "GetGrowthThreshold");
}

void culture() {
    Culture cache(nullptr);
    auto& fields = cache.m_kValues.m_kVariants;
    check(cache.GetCity() == nullptr, "culture parent");
    check(fields.m_xCurrentCulture.raw == 0, "m_xCurrentCulture");
    check(fields.m_xCultureYield.raw == 0, "m_xCultureYield");

    fields.m_iTurnsUntilExpansion = std::numeric_limits<int>::min();
    fields.m_iNextPlotCultureCost = std::numeric_limits<int>::max();
    fields.m_iNextPlotToAcquire = -10;
    fields.m_iTourism = -9;

    check(cache.GetTurnsUntilExpansion() == std::numeric_limits<int>::min(), "GetTurnsUntilExpansion");
    check(cache.GetNextPlotCultureCost() == std::numeric_limits<int>::max(), "GetNextPlotCultureCost");
    check(cache.GetNextPlot() == -10, "GetNextPlot");
    check(cache.GetTourism() == -9, "GetTourism");
}

void rock_band() {
    RockBand cache(nullptr);
    check(cache.GetUnit() == nullptr, "rock band parent");
    check(cache.GetRockBandLevel() == 1 && cache.GetAlbumSales() == 0, "starting band");
    check(!cache.IsMaxLevel() && !cache.IsMaxPromotions(), "initial flags");
    cache.m_Variants.m_iRockBandLevel = 4;
    cache.m_Variants.m_iAlbumSales = 2500;
    cache.m_Variants.m_bMaxLevel = true;
    check(cache.GetRockBandLevel() == 4 && cache.GetAlbumSales() == 2500, "recorded sales");
    check(cache.IsMaxLevel() && !cache.IsMaxPromotions(), "level flag");
    cache.m_Variants.m_bMaxLevel = false;
    cache.m_Variants.m_bMaxPromotions = true;
    check(!cache.IsMaxLevel() && cache.IsMaxPromotions(), "promotion flag");
}
} // namespace

int main() {
    growth();
    culture();
    rock_band();
}
