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

#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/Unit/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <limits>
#include <utility>
#include <stdexcept>

namespace {
using Q8 = FixedPointT<8>;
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
    fields.m_axInternationalYieldMultipliers.push_back(Q8::FromRaw(-77));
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
    event.m_GoldYield = ::GameAttribute(true, Q8{2}, Q8{25});
    event.m_GoldYield.Base().AddStep(::TrackedValue(false, Q8{1}), 7, 2, {});
    event.m_TotalMaintenance = ::GameAttribute(true, Q8::FromRaw(9 * 256 + 17), {});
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
    fields.m_xTourism.Base().AddStep(::TrackedValue(false, Q8::FromRaw(123)), 1, 2, {});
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
    event.m_FaithYield = GameAttribute(true, Q8{4}, Q8{25});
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
    event.m_FaithYield = GameAttribute(true, Q8::FromRaw(-33), {});
    cache.Uninitialize();
    check(cache.GetFaithYield().raw == 1280 && cache.GetFaithBalance().raw == -7
          && cache.GetReligionTypeCreated() == snapshot.m_eReligion
          && cache.GetPantheon() == snapshot.m_ePantheonBelief && cache.CanCreatePantheon()
          && cache.HasReligiousFoundingUnit() && !cache.HasLaunchedInquisition()
          && cache.GetReligionInMajorityOfCities() == snapshot.m_eReligionMajorityOfCities
          && cache.GetNumBeliefsEarned() == 6 && cache.GetHolyCityID() == holy
          && holy.GetOwner() == GameCore::PlayerTypes(9) && holy.GetID() == 0xf0200011 && holy.GetType() == 2,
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
    fields.m_axPointsTotal.push_back(Q8::FromRaw(513));
    fields.m_axPointsTotal.push_back(Q8::FromRaw(-17));
    fields.m_axPointsPerTurn.push_back(Q8::FromRaw(-9));
    fields.m_axPointsPerTurn.push_back(Q8::FromRaw(25));
    cache.Update(event, false);
    fields.m_axPointsTotal.clear();
    fields.m_axPointsPerTurn.clear();
    cache.Uninitialize();
    check(cache.GetPointsTotal(GreatPersonClassTypes(0)).raw == 513
          && cache.GetPointsTotal(GreatPersonClassTypes(1)).raw == -17
          && cache.GetPointsPerTurn(GreatPersonClassTypes(0)).raw == -9
          && cache.GetPointsPerTurn(GreatPersonClassTypes(1)).raw == 25, "independent class totals and rates");
    fields.m_axPointsTotal.push_back({});
    fields.m_axPointsPerTurn.push_back(Q8::FromRaw(-128));
    cache.Update(event, true);
    check(cache.GetPointsTotal(GreatPersonClassTypes(0)).raw == 0
          && cache.GetPointsPerTurn(GreatPersonClassTypes(0)).raw == -128, "class replacement");
}

struct DistrictListCache : Player::Districts {
    using Player::Districts::Districts;
    using Player::Districts::m_kDistricts;
};

struct UnitListCache : Player::Units {
    using Player::Units::Units;
    using Player::Units::m_kUnits;
    using Player::Units::Remove;
};

void unit_cache() {
    UnitListCache cache(nullptr);
    auto& list = cache.m_kUnits;
    Player::Units::UnitIDArray ids;
    ids.push_back(9);
    check(!cache.GetFirstReadyUnit() && !cache.GetUnitIDs(ids) && !ids.size(), "empty unit queries");

    constexpr unsigned id = 0x40011;
    auto* first = list.AddAt(id);
    auto* next = list.AddAt(5);
    check(list.Size() == 2 && list.Capacity() == 24 && list.AddAt(17) == first
          && *cache.begin() == first && cache.Find(0x10011) == first, "unit slots");
    check(first->GetArchaeology().GetUnit() == first && first->GetExperience().GetUnit() == first
          && first->GetRockBand().GetUnit() == first && first->GetGreatPerson().GetUnit() == first
          && !first->GetAbility().GetAbilities().size() && first->GetProperties().empty()
          && first->GetTrade().GetLastOriginTradeCityComponentID().GetID() == ~0u, "owned unit children");

    Unit::EventStream::Entry event{};
    event.m_eCommand = Unit::EventStream::Command::CREATE;
    event.m_kConstants = {id, GameCore::UnitTypes(37), GameCore::PlayerTypes(2)};
    event.m_uiMapLayer = 4;
    auto& v = event.m_kVariants;
    check(v.m_kLocation == Simulation::PlotCoord::Default() && !v.m_xMovesRemaining.raw, "unit defaults");
    v.m_eOwner = GameCore::PlayerTypes(7);
    v.m_eActivity = GameCore::UnitActivityTypes(8);
    v.m_eAutomation = GameCore::UnitAutomateTypes(-1);
    v.m_szName = "a long name stored outside the small string";
    v.m_kLocation = {15, -8};
    v.m_iDamage = 97;
    v.m_iMaxDamage = 98;
    v.m_xMovesRemaining.raw = -257;
    v.m_xMovementMovesRemaining.raw = 129;
    v.m_xFormationMovesRemaining.raw = 511;
    v.m_idArchaeologyHomeCity = 0xf0000001;
    v.m_bEmbarked = v.m_bHasHiddenVisibility = true;
    event.m_kProperties[2].Set(-19);
    event.m_kProperties[4].Set("first property");
    auto& nested = event.m_kProperties[5];
    nested.type = 10;
    nested.flags = 0x04000000u;
    nested.entries = std::make_shared<::Data::TypedVariantMap>();
    (*nested.entries)[8].Set(71);
    auto copy = event;
    auto moved = std::move(copy);
    check(moved.m_uiMapLayer == 4 && moved.m_kVariants.m_szName == v.m_szName
          && moved.m_kProperties.at(2).AsInt() == -19, "unit event copy and move");
    first->Update(moved, false);
    (*moved.m_kProperties[5].entries)[8].Set(72);
    check(first->GetProperties().at(5).entries->at(8).AsInt() == 71, "independent nested properties");
    moved.m_kProperties.clear();
    moved.m_kVariants.m_szName.clear();
    const auto key = first->GetComponentID();
    check(int(key.GetOwner()) == 7 && key.GetType() == 1 && key.GetID() == id && first->GetOriginalOwner() == GameCore::PlayerTypes(2)
          && first->GetType() == GameCore::UnitTypes(37) && first->GetActivityType() == 8
          && first->GetLocation() == v.m_kLocation && first->GetX() == 15 && first->GetY() == -8
          && first->GetName() == v.m_szName && first->GetArchaeologyHomeCity() == 0xf0000001
          && first->GetMovesRemaining().raw == -257 && first->GetMovementMovesRemaining().raw == 129
          && first->GetFormationMovesRemaining().raw == 511, "unit event fields");
    check(!first->IsDead() && !first->IsAutomated() && !first->IsCombat() && first->IsEmbarked()
          && first->HasHiddenVisibility() && first->GetProperties().at(2).AsInt() == -19
          && std::string(first->GetProperties().at(4).AsString()) == "first property", "unit event ownership");
    event.m_kConstants.m_id = 5;
    v.m_bIsReadyToSelect = true;
    v.m_eAutomation = GameCore::UnitAutomateTypes(0);
    v.m_iDamage = 98;
    v.m_iBombardCombat = 2;
    next->Update(event, true);
    check(next->IsDead() && next->IsCombat() && next->IsAutomated() && cache.GetFirstReadyUnit() == next
          && cache.GetUnitIDs(ids) == 2 && ids[0] == id && ids[1] == 5, "ready unit and full IDs");
    event.m_kConstants.m_id = id;
    event.m_kProperties.clear();
    first->Update(event, true);
    check(first->GetProperties().empty() && cache.GetFirstReadyUnit() == first, "replace properties and readiness");

    UnitExperience::EventStream::Entry xp{};
    xp.m_id = 6;
    cache.Update(xp, true);
    check(!cache.Find(6) && list.Size() == 2, "child update never creates unit");
    xp.m_id = id;
    xp.m_kValues.m_kVariants = {18, 42, 2, "Vétéran"};
    const bool flags[] = {true, false, true};
    xp.m_kValues.m_abHasPromotion.push_back(flags, 3);
    cache.Update(xp, false);
    xp.m_kValues.m_abHasPromotion.clear();
    xp.m_kValues.m_kVariants.m_sVeteranName.clear();
    const auto& experience = first->GetExperience();
    using Promotion = GameCore::UnitPromotionTypes;
    Unit::Experience::PromotionTypeArray promotions;
    promotions.push_back(Promotion(6));
    experience.GetPromotions(promotions);
    check(experience.GetExperiencePoints() == 18 && experience.GetExperienceForNextLevel() == 42
          && experience.GetLevel() == 2 && std::string(experience.GetVeteranName()) == "Vétéran"
          && !experience.HasPromotion(Promotion(-1)) && !experience.HasPromotion(Promotion(3))
          && experience.HasPromotion(Promotion(2)) && !experience.HasPromotion(Promotion(1))
          && promotions.size() == 3 && promotions[0] == Promotion(6) && promotions[1] == Promotion(0)
          && promotions[2] == Promotion(2), "owned promotion flags and appended promotions");

    UnitGreatPerson::EventStream::Entry person{};
    person.m_id = id;
    person.m_kVariants = {GameCore::GreatPersonIndividualTypes(7), GameCore::GreatPersonClassTypes(-1),
                          9, true, "name", "effect"};
    cache.Update(person, true);
    const auto& gp = first->GetGreatPerson();
    check(!gp.IsGreatPerson(), "missing person class");
    person.m_kVariants.m_eClass = GameCore::GreatPersonClassTypes(1);
    cache.Update(person, false);
    person.m_kVariants.m_sPassiveNameText.clear();
    check(gp.IsGreatPerson() && gp.GetActionCharges() == 9 && gp.HasPassiveEffect()
          && gp.GetPassiveNameText() == "name" && gp.GetPassiveEffectText() == "effect", "great person event");

    UnitRockBand::EventStream::Entry band{};
    band.m_id = id;
    band.m_kVariants.m_iAlbumSales = 211;
    cache.Update(band, true);
    check(first->GetRockBand().GetAlbumSales() == 211, "rock band event");

    GameCore::Unit::Instance source{2, 7, 15};
    source.veteran.abilities = {0, 1, -1, 2};
    Unit::Ability ability(first);
    ability.Initialize(&source, false);
    check(ability.GetAbilities().size() == 2 && ability.GetAbilities()[1] == GameCore::UnitAbilityTypes(3),
          "positive live abilities in index order");
    UnitAbility::EventStream::Entry abilities{};
    abilities.m_id = id;
    Unit::Ability::Fill(&source, &abilities.m_kVariants);
    cache.Update(abilities, false);
    source.veteran.abilities.clear();
    ability.Update(&source, true, true);
    abilities.m_kVariants.m_aAbilities.clear();
    check(!ability.GetAbilities().size() && first->GetAbility().GetAbilities().size() == 2
          && first->GetAbility().GetAbilities()[0] == GameCore::UnitAbilityTypes(1), "ability ownership");

    source.archaeology = {15, 0x80000002u, 4, 19, 12, false, true};
    Unit::Archaeology archaeology(first);
    archaeology.Initialize(&source.archaeology, false);
    check(archaeology.GetArtifactIndex() == 19, "archaeology initialization");
    source.archaeology.artifact = 23;
    archaeology.Update(&source.archaeology, false, true);
    UnitArchaeology::EventStream::Entry dig{};
    dig.m_id = id;
    Unit::Archaeology::Fill(nullptr, nullptr);
    Unit::Archaeology::Fill(&source.archaeology, &dig.m_kVariants);
    cache.Update(dig, false);
    const auto& result = first->GetArchaeology();
    check(archaeology.GetArtifactIndex() == 23 && result.GetHomeCityID() == 0x80000002u
          && result.GetHomeBuilding() == GameCore::BuildingTypes(4) && result.GetArtifactIndex() == 23
          && result.GetGreatWorkIndex() == GameCore::GreatWorkListIndex(12)
          && dig.m_kVariants.m_bCanExtractSeaArtifacts && !dig.m_kVariants.m_bChoosingArtifact, "archaeology fill");

    source.trade.origin = {3, 42};
    source.trade.destination = {7, 0xf0000003u};
    Unit::Trade trade(first);
    trade.Initialize(&source.trade, true);
    check(trade.GetLastOriginTradeCityComponentID().GetID() == 42, "trade initialization");
    source.trade.origin.id = 43;
    trade.Update(&source.trade, false, true);
    UnitTrade::EventStream::Entry route{};
    route.m_id = id;
    Unit::Trade::Fill(&source.trade, &route.m_kVariants);
    cache.Update(route, true);
    const auto from = first->GetTrade().GetLastOriginTradeCityComponentID();
    const auto to = first->GetTrade().GetLastDestinationTradeCityComponentID();
    check(trade.GetLastOriginTradeCityComponentID().GetID() == 43 && int(from.GetOwner()) == 3 && from.GetID() == 43
          && from.GetType() == 2 && int(to.GetOwner()) == 7 && to.GetID() == 0xf0000003u && to.GetType() == 2, "trade city components");

    cache.Remove(id);
    check(!cache.Find(id) && cache.GetFirstReadyUnit() == next, "remove populated unit");
    auto* reused = list.AddAt(id);
    check(reused == first && !reused->GetAbility().GetAbilities().size()
          && !reused->GetExperience().HasPromotion(Promotion(2))
          && reused->GetRockBand().GetAlbumSales() == 0, "slot reuse reconstructs children");
    cache.Uninitialize();
    check(!cache.GetList().Size() && list.Capacity() == 24 && !cache.Find(id), "clear populated units");
    list.AddAt(id)->Update(event, false);
}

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
    check(!district->GetAirUnitCount() && district->GetLocation() == Simulation::PlotCoord::Default(),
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
    fields.m_aChildUnits.push_back({GameCore::PlayerTypes(3), 10, GameCore::Player::ComponentID::UNIT});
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
    fields.m_aChildUnits.push_back({GameCore::PlayerTypes(3), 11, GameCore::Player::ComponentID::UNIT});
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
    unit_cache();
    district_cache();
    influence_cache();
    resources_cache();
    improvements_cache();
    influence_map_cache();
}
