#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/Entry.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"

#include <limits>
#include <utility>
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

void trade_cache() {
    Player::Trade cache(nullptr);
    using GameCore::YieldTypes;
    check(cache.GetInternationalYieldModifier(YieldTypes(0)).raw == 256, "empty trade multiplier");
    PlayerTrade::EventStream::Entry event;
    event.m_ePlayer = GameCore::PlayerTypes(4);
    auto& fields = event.m_kVariants;
    fields.m_iNumOutgoingRoutes = 2;
    fields.m_iOutgoingRouteCapacity = 3;
    fields.m_iFavorPerTurnFromTradingPartners = -4;
    fields.m_iLandRangeRefuel = 5;
    fields.m_iWaterRangeRefuel = 6;
    fields.m_axInternationalYieldMultipliers.push_back(c6::FixedPointT<8>{-77});
    auto copy = event;
    auto moved = std::move(copy);
    cache.Update(moved, false);
    moved.m_kVariants.m_axInternationalYieldMultipliers.clear();
    check(fields.m_axInternationalYieldMultipliers.size() == 1 && moved.m_ePlayer == event.m_ePlayer,
          "independent trade event copy");
    check(cache.GetNumOutgoingRoutes() == 2 && cache.GetOutgoingRouteCapacity() == 3
          && cache.CalcFavorPerTurnFromTradePartners() == -4 && cache.GetLandRangeRefuel() == 5
          && cache.GetWaterRangeRefuel() == 6, "trade reflection");
    check(cache.GetInternationalYieldModifier(YieldTypes(0)).raw == -77
          && cache.GetInternationalYieldModifier(YieldTypes(-1)).raw == 256
          && cache.GetInternationalYieldModifier(YieldTypes(1)).raw == 256, "trade multiplier bounds");
    cache.Update(moved, true);
    check(cache.GetInternationalYieldModifier(YieldTypes(0)).raw == 256, "replace trade array");
}

void treasury_cache() {
    Player::Treasury cache(nullptr);
    check(cache.GetGoldYield().raw == 0 && cache.GetGoldBalance().raw == 0
          && cache.GetTotalMaintenance() == 0, "initial treasury");
    PlayerTreasury::EventStream::Entry event;
    check(event.m_GoldYield.Base().IncludeSteps() && event.m_TotalMaintenance.Modifier().IncludeSteps(),
          "tracked treasury values");
    auto& fields = event.m_kVariants;
    fields.m_xGoldBalance.raw = -37;
    fields.m_iBuildingMaintenance = 1;
    fields.m_iDistrictMaintenance = 2;
    fields.m_iUnitMaintenance = 3;
    fields.m_iUnitMaintenanceDiscountPerUnit = 4;
    fields.m_iWMDMaintenance = 5;
    event.m_GoldYield = ::GameAttribute(true, {512}, {25 * 256});
    event.m_GoldYield.Base().AddStep(::TrackedValue(false, {256}), 7, 2, {});
    event.m_TotalMaintenance = ::GameAttribute(true, {9 * 256 + 17}, {});
    cache.Update(event, true);
    event.m_GoldYield = ::GameAttribute(true, {}, {});
    check(cache.GetGoldBalance().raw == -37 && cache.GetGoldYield().raw == 960
          && cache.GetTotalMaintenance() == 9, "treasury tracked values and truncation");
    check(cache.GetBuildingMaintenance() == 1 && cache.GetDistrictMaintenance() == 2
          && cache.GetUnitMaintenance() == 3 && cache.GetMaintDiscountPerUnit() == 4
          && cache.GetWMDMaintenance() == 5, "treasury components");
    cache.Update(event, false);
    check(cache.GetGoldYield().raw == 0, "replace tracked yield");
}

void stats_cache() {
    using GameCore::ProjectTypes;
    Player::Stats cache(nullptr);
    check(cache.GetNumProjectsAdvanced(ProjectTypes(0)) == 0 && cache.GetTourism().raw == 0,
          "initial projects and tourism");
    PlayerStats::EventStream::Entry event;
    event.m_ePlayer = GameCore::PlayerTypes(7);
    auto& fields = event.m_kVariants;
    fields.m_iNumTechsResearched = 1;
    fields.m_iNumCivicsCompleted = 2;
    fields.m_iMilitaryStrength = 3;
    fields.m_iMilitaryStrengthWithoutTreasury = 4;
    fields.m_iNumCitiesFollowingReligion = 5;
    fields.m_viNumProjectsAdvanced.push_back(17);
    fields.m_xTourism.Base().AddStep(::TrackedValue(false, {123}), 1, 2, {});
    auto copy = event;
    auto moved = std::move(copy);
    check(copy.m_kVariants.m_viNumProjectsAdvanced.size() == 0 && moved.m_ePlayer == event.m_ePlayer
          && moved.m_kVariants.m_xTourism.Base().Steps().size() == 1, "project and tourism move");
    cache.Update(moved, true);
    moved.m_kVariants.m_viNumProjectsAdvanced.clear();
    moved.m_kVariants.m_xTourism = ::GameAttribute(true, {}, {});
    check(cache.GetNumTechsResearched() == 1 && cache.GetNumCivicsCompleted() == 2
          && cache.GetMilitaryStrength() == 3 && cache.GetMilitaryStrengthWithoutTreasury() == 4
          && cache.GetNumCitiesFollowingReligion() == 5, "stat fields");
    check(cache.GetTourism().raw == 123 && cache.GetNumProjectsAdvanced(ProjectTypes(0)) == 17
          && cache.GetNumProjectsAdvanced(ProjectTypes(-1)) == 0
          && cache.GetNumProjectsAdvanced(ProjectTypes(1)) == 0, "project bounds and tourism");
    cache.Update(moved, false);
    check(cache.GetNumProjectsAdvanced(ProjectTypes(0)) == 0 && fields.m_viNumProjectsAdvanced.size() == 1,
          "independent project storage");
}

void religion_cache() {
    static_assert(sizeof(GameCore::PlayerReligion::Reflection::Variants1) == 0x30);
    Player::Religion cache(nullptr);
    GameCore::PlayerReligion::Reflection::Variants1 fields;
    check(cache.GetFaithYield().raw == 0 && cache.GetFaithBalance().raw == 0
          && fields.m_xFaithYield.raw == 0 && fields.m_iHolyCityID.IsInvalid()
          && fields.m_iHolyCityID.GetType() == 2, "initial faith and holy city");
    PlayerReligion::EventStream::Entry event;
    check(event.m_FaithYield.Base().IncludeSteps() && event.m_FaithYield.Modifier().IncludeSteps()
          && cache.GetHolyCityID().IsInvalid(), "religion event defaults");
    event.m_ePlayer = GameCore::PlayerTypes(4);
    event.m_FaithYield = GameAttribute(true, {1024}, {25 * 256});
    auto& snapshot = event.m_kVariants;
    snapshot.m_xFaithYield.raw = 41;
    snapshot.m_xFaithBalance.raw = -7;
    snapshot.m_eReligion = GameCore::ReligionTypes(3);
    snapshot.m_ePantheonBelief = GameCore::BeliefTypes(5);
    snapshot.m_bHasReligiousFoundingUnit = true;
    snapshot.m_bHasLaunchedInquisition = false;
    snapshot.m_eReligionMajorityOfCities = GameCore::ReligionTypes(8);
    snapshot.m_iGetNumBeliefsEarned = 6;
    snapshot.m_iHolyCityID = GameCore::Player::CityID(GameCore::PlayerTypes(9), 0xf0200011);
    snapshot.m_bCanCreatePantheon = true;
    check(&(fields = snapshot) == &fields && fields.m_xFaithYield.raw == 41, "reflection faith copy");
    cache.Update(event, false);
    const auto holy = cache.GetHolyCityID();
    snapshot.m_iHolyCityID.Reset();
    event.m_FaithYield = GameAttribute(true, {-33}, {});
    cache.Uninitialize();
    check(cache.GetFaithYield().raw == 1280 && cache.GetFaithBalance().raw == -7
          && cache.GetReligionTypeCreated() == snapshot.m_eReligion
          && cache.GetPantheon() == snapshot.m_ePantheonBelief && cache.CanCreatePantheon()
          && cache.HasReligiousFoundingUnit() && !cache.HasLaunchedInquisition()
          && cache.GetReligionInMajorityOfCities() == snapshot.m_eReligionMajorityOfCities
          && cache.GetNumBeliefsEarned() == 6 && cache.GetHolyCityID() == holy
          && holy.GetOwner() == 9 && holy.GetID() == 0xf0200011 && holy.GetType() == 2,
          "religion event preserves tracked yield separately from reflection");
    cache.Update(event, true);
    check(cache.GetHolyCityID().IsInvalid() && cache.GetFaithYield().raw == -33, "faith replacement");
}

void wmd_cache() {
    using GameCore::WMDTypes;
    Player::WMDs cache(nullptr);
    check(cache.GetWeaponCount(WMDTypes(-1)) == -1 && !cache.CanDeployWMD(WMDTypes(-1)), "empty sentinel");
    PlayerWMDs::EventStream::Entry event;
    event.m_ePlayer = GameCore::PlayerTypes(4);
    const int counts[]{-3, 0, 7};
    event.m_kValues.m_aiWMDs.push_back(counts, 3);
    auto copy = event;
    auto moved = std::move(copy);
    event.m_kValues.m_aiWMDs.clear();
    check(moved.m_ePlayer == event.m_ePlayer && moved.m_kValues.m_aiWMDs.size() == 3
          && copy.m_kValues.m_aiWMDs.size() == 0, "event counts owned after copy and move");
    cache.Update(moved);
    moved.m_kValues.m_aiWMDs.clear();
    cache.Uninitialize();
    for (int i = 0; i < 3; ++i) {
        check(cache.GetWeaponCount(WMDTypes(i)) == counts[i]
              && cache.CanDeployWMD(WMDTypes(i)) == (counts[i] > 0), "signed counts");
    }
    moved.m_kValues.m_aiWMDs.push_back(2);
    cache.Update(moved);
    check(cache.GetWeaponCount(WMDTypes(0)) == 2, "replace counts");
}

void great_people_cache() {
    using GameCore::GreatPersonClassTypes;
    Player::GreatPeoplePoints cache(nullptr);
    PlayerGreatPeoplePoints::EventStream::Entry event;
    event.m_ePlayer = GameCore::PlayerTypes(2);
    auto& fields = event.m_kVariants;
    fields.m_axPointsTotal.push_back({513});
    fields.m_axPointsTotal.push_back({-17});
    fields.m_axPointsPerTurn.push_back({-9});
    fields.m_axPointsPerTurn.push_back({25});
    cache.Update(event, false);
    fields.m_axPointsTotal.clear();
    fields.m_axPointsPerTurn.clear();
    cache.Uninitialize();
    check(cache.GetPointsTotal(GreatPersonClassTypes(0)).raw == 513
          && cache.GetPointsTotal(GreatPersonClassTypes(1)).raw == -17
          && cache.GetPointsPerTurn(GreatPersonClassTypes(0)).raw == -9
          && cache.GetPointsPerTurn(GreatPersonClassTypes(1)).raw == 25, "independent class totals and rates");
    fields.m_axPointsTotal.push_back({0});
    fields.m_axPointsPerTurn.push_back({-128});
    cache.Update(event, true);
    check(cache.GetPointsTotal(GreatPersonClassTypes(0)).raw == 0
          && cache.GetPointsPerTurn(GreatPersonClassTypes(0)).raw == -128, "class replacement");
}

struct DistrictListCache : Player::Districts {
    using Player::Districts::Districts;
    using Player::Districts::m_kDistricts;
};

void player_lists() {
    Player::Cities cities(nullptr);
    const auto& view = cities;
    check(!cities.GetList().Size() && !(cities.begin() != cities.end())
          && !(view.Begin() != view.End()) && !(view.begin() != view.end())
          && !(view.cbegin() != view.cend()) && !cities.Find(0), "empty cities");
    cities.Uninitialize();
    Player::Units units(nullptr);
    check(!units.GetParent() && !units.GetList().Size() && !(units.Begin() != units.End())
          && !(units.begin() != units.end()) && !units.Find(~0u), "empty units");
    units.Uninitialize();

    DistrictListCache cache(nullptr);
    auto& list = cache.m_kDistricts;
    check(&list == &cache.GetList() && !list.Capacity() && !cache.Find(1), "empty districts");
    auto* a = list.AddAt(0x20011);
    auto* b = list.AddAt(0);
    auto* c = list.AddAt(7);
    check(list.Size() == 3 && list.GetLastIndex() == 17 && list.Capacity() == 24
          && list.AddAt(17) == a && cache.Find(0x30011) == a && !cache.Find(8)
          && !cache.Find(24) && !cache.Find(~0u), "sparse reflected IDs and duplicate slots");
    auto it = cache.Begin();
    check(*it == a && *++it == b && *++it == c && !(++it != cache.End()), "allocation order");
    list.Remove(0);
    list.Remove(0);
    list.Remove(32);
    it = cache.Begin();
    check(!cache.Find(0) && list.Size() == 2 && *++it == c, "unlink middle and ignore misses");
    list.Remove(7);
    list.AddAt(1);
    list.Remove(17);
    check(list.Size() == 1 && *cache.Begin() == cache.Find(1) && list.GetLastIndex() == 17,
          "unlink tail and head without lowering last index");
    list.Remove(1);
    check(!list.Size() && !(cache.Begin() != cache.End()), "unlink only entry");
    list.AddAt(17);
    cache.Uninitialize();
    check(!list.Size() && !list.GetLastIndex() && list.Capacity() == 24
          && !cache.Find(17) && !cache.Begin().data(), "clear retains blocks");
    list.AddAt(0);
    check(cache.Find(0) && list.Size() == 1, "reuse cleared storage");
}

void district_cache() {
    static_assert(sizeof(District::Instance) == 0x58 && sizeof(District::EventStream::Entry) == 0x58);
    DistrictListCache cache(nullptr);
    auto* district = cache.m_kDistricts.AddAt(9);
    check(!district->GetAirUnitCount() && district->GetLocation() == c6::PlotCoord::Default(),
          "district defaults");
    District::EventStream::Entry event;
    event.m_eCommand = District::EventStream::Command::UPDATE;
    auto& constants = event.m_kConstants;
    constants.m_id = 0x10009;
    constants.m_kLocation = {-4, 35};
    constants.m_eDistrictType = GameCore::DistrictTypes(15);
    constants.m_bIsCityCenter = true;
    auto& fields = event.m_kVariants;
    fields.m_eOwner = GameCore::PlayerTypes(3);
    fields.m_iCityID = 0x30006;
    fields.m_iGarrisonDamage = 7;
    fields.m_iOuterDefensesDamage = 19;
    fields.m_iRemainingAttacks = 1;
    fields.m_iExtraRegionalRange = 2;
    fields.m_iExtraRegionalEntertainment = -3;
    fields.m_bIsComplete = true;
    fields.m_bIsPillaged = false;
    fields.m_bUnderSiege = true;
    fields.m_iAirSlots = 4;
    fields.m_aChildUnits.push_back({3, 1, 10});
    auto copy = event;
    auto moved = std::move(copy);
    fields.m_aChildUnits.clear();
    check(moved.m_eCommand == event.m_eCommand && moved.m_kVariants.m_aChildUnits[0].GetID() == 10,
          "district event move after deep copy");
    district->Update(moved, false);
    moved.m_kVariants.m_aChildUnits.clear();
    check(district->GetID() == constants.m_id && district->GetLocation() == constants.m_kLocation
          && district->GetX() == -4 && district->GetY() == 35 && district->IsCityCenter()
          && district->GetType() == constants.m_eDistrictType && district->GetOwner() == fields.m_eOwner
          && district->GetCityID() == GameCore::Player::CityID(fields.m_eOwner, fields.m_iCityID)
          && district->GetExtraRegionalRange() == 2 && district->GetExtraRegionalEntertainment() == -3
          && district->IsComplete() && !district->IsPillaged() && district->IsUnderSiege()
          && district->GetAirSlots() == 4 && district->GetAirUnitCount() == 1, "district snapshot");
    check(district->GetDamage(GameCore::DefenseTypes(0x5e97d629)) == 7
          && district->GetDamage(GameCore::DefenseTypes(0x6da56a3d)) == 19
          && district->GetDamage(GameCore::DefenseTypes(0)) == -1, "district defense selection");
    district->Uninitialize();
    check(!district->GetAirUnitCount() && district->GetAirSlots() == 4, "clear children only");
    fields.m_aChildUnits.push_back({3, 1, 11});
    district->Update(event, true);
    check(district->GetAirUnitCount() == 1, "destroy populated district on scope exit");
}

void influence_cache() {
    using GameCore::PlayerTypes;
    Player::Influence cache(nullptr);
    check(cache.GetPointsEarned().raw == 0 && cache.GetPointsPerTurn().raw == 0, "initial influence");
    PlayerInfluence::EventStream::Entry event;
    event.m_ePlayer = PlayerTypes(3);
    auto& fields = event.m_kVariants;
    fields.m_bCanGiveInfluence = true;
    fields.m_bCanReceiveInfluence = false;
    fields.m_xPointsEarned.raw = 345;
    fields.m_xPointsPerTurn.raw = -17;
    fields.m_iPointsThreshold = 2;
    fields.m_iTokensPerThreshold = 3;
    fields.m_iTokensToGive = 4;
    fields.m_eSuzerainPlayer = PlayerTypes(5);
    fields.m_bIsSuzerainUniqueBonusDisabled = true;
    fields.m_iMostTokensReceived = 6;
    fields.m_iLevyTurnCounter = 7;
    fields.m_iLevyTurnLimit = 8;
    fields.m_aiTokensReceived.fill(0);
    fields.m_abCanGiveInfluenceToPlayer.fill(false);
    fields.m_aiTokensReceived[0] = 6;
    fields.m_abCanGiveInfluenceToPlayer[63] = true;
    auto copy = event;
    auto moved = std::move(copy);
    cache.Update(moved, false);
    check(moved.m_ePlayer == event.m_ePlayer && cache.CanGiveInfluence() && !cache.CanReceiveInfluence()
          && cache.GetPointsEarned().raw == 345 && cache.GetPointsPerTurn().raw == -17
          && cache.GetSuzerain() == PlayerTypes(5) && cache.GetLevyTurnLimit() == 8, "influence reflection");
    check(cache.GetTokensReceived(PlayerTypes(0)) == 6 && cache.GetTokensReceived(PlayerTypes(63)) == 0
          && !cache.CanGiveTokensToPlayer(PlayerTypes(0)) && cache.CanGiveTokensToPlayer(PlayerTypes(63)),
          "first and last influence slots");
}

void resources_cache() {
    using GameCore::ResourceTypes;
    Player::Resources cache(nullptr);
    PlayerResources::EventStream::Entry event;
    auto& values = event.m_kValues;
    check(values.m_aiResources.size() == 0 && values.m_aiResourceStockpileCap.size() == 0,
          "initial resource vectors");
    const auto iron = ResourceTypes(2);
    const auto coal = ResourceTypes(3);
    const GameCore::Player::CityResource rows[]{{7, iron}, {7, coal}, {8, iron}, {7, iron}};
    values.m_aCityResourceAllocation.push_back(rows, 4);
    values.m_aiResources.push_back(2);
    values.m_aiResourceStockpileCap.push_back(6);
    cache.Update(event, true);
    values.m_aCityResourceAllocation.clear();
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> cities;
    ::Types::Vector<ResourceTypes, ::Types::LinearAlloc::Default<1, 0>> resources;
    cities.push_back(17);
    cache.GetResourceAllocationCities(iron, cities);
    cache.GetCityResourceAllocations(7, resources);
    check(cities.size() == 3 && cities[0] == 7 && cities[1] == 8 && cities[2] == 7,
          "city order and duplicate allocations");
    check(resources.size() == 3 && resources[0] == iron && resources[1] == coal && resources[2] == iron,
          "resource order and duplicate allocations");
    cache.Update(event, false);
    cache.GetResourceAllocationCities(iron, cities);
    cache.GetCityResourceAllocations(7, resources);
    check(!cities.size() && !resources.size(), "replace and clear allocations");
}

void improvements_cache() {
    Player::Improvements cache(nullptr);
    PlayerImprovements::EventStream::Entry event;
    event.m_ePlayer = GameCore::PlayerTypes(5);
    const int plots[]{12, 4, 12};
    event.m_kValues.m_aiImprovements.push_back(plots, 3);
    auto copy = event;
    auto moved = std::move(copy);
    cache.Update(moved);
    moved.m_kValues.m_aiImprovements.clear();
    Player::Improvements::ImprovementLocationArray out;
    out.push_back(8);
    cache.GetImprovementPlots(out);
    check(out.size() == 4 && out[0] == 8 && out[1] == 12 && out[2] == 4 && out[3] == 12,
          "append improvement plots in snapshot order");
    check(event.m_kValues.m_aiImprovements.size() == 3 && copy.m_kValues.m_aiImprovements.size() == 0
          && moved.m_ePlayer == event.m_ePlayer, "improvement event ownership");
}

void influence_map_cache() {
    AI::InfluenceMap cache(nullptr);
    check(cache.NumCells() == 0 && cache.Find(0u) == -1, "empty AI influence");
    AI::InfluenceMap::ShortArray input;
    const short cells[]{-32768, 32767};
    input.push_back(cells, 2);
    cache.Update(input);
    input.clear();
    check(cache.NumCells() == 2 && cache.Find(0u) == -32768 && cache.Find(1u) == 32767
          && cache.Find(2u) == -1 && cache.Find(UINT32_MAX) == -1, "signed influence and bounds");
    cache.Update(input);
    check(cache.NumCells() == 0, "replace influence");
}
} // namespace

int main() {
    growth();
    culture();
    rock_band();
    trade_cache();
    treasury_cache();
    stats_cache();
    religion_cache();
    wmd_cache();
    great_people_cache();
    player_lists();
    district_cache();
    influence_cache();
    resources_cache();
    improvements_cache();
    influence_map_cache();
}
