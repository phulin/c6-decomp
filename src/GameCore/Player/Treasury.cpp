#include "GameCore/Definition/Building_XP2Maintenance.inl"
#include "c6elems.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/BuildingMaintenance.inl"
#include "FixedPointT.inl"
#include "FAutoVariableArithmetic.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Treasury.inl"
#include "GameCore/Player/TreasuryUnitMaintenance.inl"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

GameCore::Player::Instance & Treasury::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "GameAttribute.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Game/TreasuryParameters.inl"
#include "GameCore/Definition/UnitMaintenance.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/BuildingTraits.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/WMD.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "Types/Vector.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "AutoVariable/Functions.hpp"
#include "Localization/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "TrackedValue.hpp"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b99ee0
GameCore::FixedPoint Treasury::ApplySiphonLosses() {
    FixedPoint xLosses(0);
    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    decltype(kPlayerCities.Begin()) cityIt;
    cityIt = kPlayerCities.Begin();
    for (; cityIt != kPlayerCities.End(); cityIt++) {
        const GameCore::City::Instance& kCity = *cityIt;
        const int iSiphonedGold = kCity.GetGold().GetSiphonedGold();
        if (iSiphonedGold > 0) {
            int iSiphonReduction;
            FixedPoint xYield = kCity.GetYield(YIELD_GOLD);
            if (iSiphonedGold > xYield.AsInt()) {
                xLosses += FixedPoint(xYield.AsInt());
                iSiphonReduction = xYield.AsInt();
            } else {
                xLosses += FixedPoint(iSiphonedGold);
                iSiphonReduction = iSiphonedGold;
            }
            GameCore::City::CManager::EditCity(cityIt.operator->()->GetComponentID())->EditGold().ChangeSiphonedGold(-iSiphonReduction);
        }
    }
    return xLosses;
}

// Linux XP2 RVA 0x2b9a280
void Treasury::ApplyBankruptcyPenalties() {
    const int iBalance = m_xGoldBalance.get().AsInt();
    if (iBalance >= 0) return;
    if (iBalance <= Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE()) {
        m_iBankruptcyAmenities = 1;
        const int iExtra = (iBalance - Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE()) /
            Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS();
        m_iBankruptcyAmenities = m_iBankruptcyAmenities.get() + iExtra;
    }
    if (iBalance <= Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE()) {
        const int iExtra = (iBalance - Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE()) /
            Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT();
        if (iExtra >= 0) {
            const int iUnitsToDisband = iExtra + 1;
            for (int iI = 0; iI < iUnitsToDisband; ++iI) {
                DisbandUnit();
            }
        }
    }
    Reporting::Notification::Send(GetPlayer().GetID(), Reporting::Notification::Type(0x6de806ec));
}

// Linux XP2 RVA 0x2b9a450
GameAttribute Treasury::CalculateGoldYield(bool bIncludeSteps) const {
    GameAttribute value(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    if (GetPlayer().GetCulture().IsInAnarchy()) {
        value.Base().AddStep("LOC_PLAYER_YIELD_GOLD_FROM_ANARCHY");
        return value;
    }

    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount()) {
        TrackedValue fromCities(false, FixedPoint(0));
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            const GameCore::City::Instance& kCity = *cityIt;
            fromCities.AddStep(kCity.GetYield(YIELD_GOLD), "LOC_PLAYER_YIELD_GOLD_FROM_CITY", kCity.GetName());
        }
        value.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_GOLD_FROM_CITIES");
    }

    const int iValuePerTourism = Context::Globals::GetParameters()->NATIONAL_PARK_GOLD_YIELD_PER_TOURISM();
    if (iValuePerTourism > 0 && kPlayerCities.GetCount()) {
        int iParkValue = 0;
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            const GameCore::City::Instance& kCity = *cityIt;
            iParkValue += GameCore::Game::NationalParks::Get().GetParkTourismForCity(&kCity) * iValuePerTourism;
        }
        value.Base().AddStep(FixedPoint(iParkValue),
            "LOC_PLAYER_YIELD_GOLD_FROM_NATIONAL_PARKS");
    }

    value.Base().AddStep(GetPlayer().GetReligion().GetYieldFromBeliefs(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_FROM_BELIEFS");
    value.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromGivenTokens(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_FROM_TOKENS");
    value.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromTributaries(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_FROM_TRIBUTARIES");

    TrackedValue fromDeals(bIncludeSteps, FixedPoint(0));
    for (const auto& dealId : m_aiGoldDiplomaticDeals.get()) {
        const auto* const dealItem = GameCore::Diplomacy::Deal::Manager::GetDealItemByID(dealId.first, dealId.second);
        if (dealItem && dealItem->GetToPlayer() == m_pPlayer->GetID()) {
            const GameCore::Player::Instance& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(dealItem->GetFromPlayer());
            fromDeals.AddStep(FixedPoint(dealItem->GetAmount()), "LOC_PLAYER_YIELD_GOLD_FROM_DEAL_ITEM", otherPlayer.GetName(),
                dealItem->GetDuration() - Context::Globals::GetGame()->GetCurrentGameTurn() + dealItem->GetEnactedTurn());
        }
    }
    value.Base().AddStep(std::move(fromDeals), "LOC_PLAYER_YIELD_GOLD_FROM_DEALS");

    value.Base().AddStep(FixedPoint(GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(YIELD_GOLD)),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    value.Base().AddStep(FixedPoint(GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(YIELD_GOLD)),
        "LOC_PLAYER_YIELD_EMBASSIES");
    const auto& economicManager = GameCore::Game::Economic::Manager::Get();
    if (economicManager.IsAllowedToUse(GetPlayer().GetID())) {
        const int iValue = economicManager.GetGoldFromMonopolies(GetPlayer().GetID());
        if (iValue > 0) {
            value.Base().AddStep(FixedPoint(iValue), "LOC_PLAYER_YIELD_GOLD_FROM_MONOPOLIES");
        }
    }

    if (GetGoldInterestPercent() > FixedPoint(0)) {
        FixedPoint xInterest = GetGoldBalance().ScaleByPercentage(GetGoldInterestPercent(), nullptr);
        FixedPoint xMaxInterest(Context::Globals::GetParameters()->GOLD_INTEREST_MAX_PER_TURN());
        xInterest = (xInterest < xMaxInterest) ? xInterest : xMaxInterest;
        value.Base().AddStep(xInterest, "LOC_PLAYER_YIELD_GOLD_FROM_INTEREST");
    }
    value.Base().AddStep(GetGoldRateChange(), "LOC_PLAYER_YIELD_GOLD_FROM_OTHER");
    value.Modifier().AddStep(GetPlayer().GetInfluence().GetYieldModifierFromTributaries(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_MODIFIER_FROM_TRIBUTARIES");
    value.Modifier().AddStep(GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    return value;
}

// Linux XP2 RVA 0x2b9b400
GameAttribute Treasury::CalculateTotalMaintenance(bool bIncludeSteps) const {
    GameAttribute value(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    TrackedValue fromCities = CalculateMaintenanceFromCities(false);
    TrackedValue fromUnits = CalculateUnitMaintenance(false);
    TrackedValue fromWMDS = CalculateWMDMaintenance(false);
    value.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_CITIES");
    value.Base().AddStep(std::move(fromUnits), "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNITS");
    value.Base().AddStep(std::move(fromWMDS), "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_WMDS");

    TrackedValue fromTrade(bIncludeSteps, FixedPoint(0));
    for (const auto& dealId : m_aiGoldDiplomaticDeals.get()) {
        const auto* const dealItem = GameCore::Diplomacy::Deal::Manager::GetDealItemByID(dealId.first, dealId.second);
        if (dealItem && dealItem->GetFromPlayer() == m_pPlayer->GetID()) {
            const GameCore::Player::Instance& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(dealItem->GetToPlayer());
            fromTrade.AddStep(FixedPoint(dealItem->GetAmount()), "LOC_PLAYER_GOLD_COST_FROM_DEAL_ITEM", otherPlayer.GetName(),
                dealItem->GetDuration() - Context::Globals::GetGame()->GetCurrentGameTurn() + dealItem->GetEnactedTurn());
        }
    }
    value.Base().AddStep(std::move(fromTrade), "LOC_PLAYER_GOLD_COST_FROM_DEALS");
    return value;
}

// Linux XP2 RVA 0x2b9b6d0
TrackedValue Treasury::CalculateMaintenanceFromCities(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const auto& buildingInfos = Definitions::GetBuildingDefinitions();
    const auto& districtInfos = Definitions::GetDistrictDefinitions();
    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount()) {
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            FixedPoint amount(0);
            const GameCore::City::Instance& kCity = *cityIt;
            const GameCore::City::Buildings& buildings = kCity.GetBuildings();
            for (auto* const& buildingInfo : buildingInfos) {
                amount += FixedPoint(buildings.GetBuildingMaintenance(
                    static_cast<GameCore::BuildingTypes>(buildingInfo->GetCollectionIndex())));
            }
            const GameCore::City::Districts& districts = kCity.GetDistricts();
            for (auto* const& districtInfo : districtInfos) {
                if (districts.HasDistrict(
                        static_cast<GameCore::DistrictTypes>(districtInfo->GetCollectionIndex()), true, false) &&
                    !districts.AreAllPillaged(
                        static_cast<GameCore::DistrictTypes>(districtInfo->GetCollectionIndex()))) {
                    amount += FixedPoint(districtInfo->GetMaintenance());
                }
            }
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_CITY", kCity.GetName());
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b9b940
TrackedValue Treasury::CalculateUnitMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    const auto& units = Definitions::GetUnitDefinitions();
    int iDiscount = GetMaintDiscountPerUnit();
    for (auto* const& unit : units) {
        int iMaintPer = unit->GetMaintenance();
        if (iMaintPer <= 0) continue;
        if (iMaintPer > iDiscount) {
            int count = stats.GetNumUnitsOfType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()),
                GameCore::MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
            FixedPoint amount((iMaintPer - iDiscount) * count);
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNIT", unit->GetName(), iMaintPer, iDiscount, count);
        }
        int iCorpsMaintenanceCost = (FixedPoint(iMaintPer) * FixedPoint(
            Context::Globals::GetParameters()->UNIT_CORPS_COST_MODIFIER())).Round();
        if (iCorpsMaintenanceCost > iDiscount) {
            int count = stats.GetNumUnitsOfType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()),
                GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION, false, false);
            FixedPoint amount((iCorpsMaintenanceCost - iDiscount) * count);
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNIT", unit->GetName(),
                iCorpsMaintenanceCost, iDiscount, count);
        }
        int iArmyMaintenanceCost = (FixedPoint(iMaintPer) * FixedPoint(
            Context::Globals::GetParameters()->UNIT_ARMY_COST_MODIFIER())).Round();
        if (iArmyMaintenanceCost > iDiscount) {
            int count = stats.GetNumUnitsOfType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()),
                GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION, false, false);
            FixedPoint amount((iArmyMaintenanceCost - iDiscount) * count);
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNIT", unit->GetName(),
                iArmyMaintenanceCost, iDiscount, count);
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b9bc60
TrackedValue Treasury::CalculateWMDMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    const auto& wmds = Definitions::GetWMDDefinitions();
    FixedPoint xDiscount(1);
    if (GetMaintDiscountPerWMDModifier() > 0) {
        xDiscount = FixedPoint(GetMaintDiscountPerWMDModifier()) / FixedPoint(100);
    }
    for (auto* const& wmd : wmds) {
        const int iMaintPer = wmd->GetMaintenance();
        if (iMaintPer <= 0) continue;
        const int count = stats.GetNumWMDsOfType(static_cast<GameCore::WMDTypes>(wmd->GetCollectionIndex()));
        const int iAmount = iMaintPer * count;
        const FixedPoint amount = FixedPoint(iAmount) * xDiscount;
        value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_WMD", wmd->GetName());
    }
    return value;
}

// Linux XP2 RVA 0x2b9be00
TrackedValue Treasury::CalculateBuildingMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto* const& bldg : buildings) {
        const GameCore::Definition::Building_XP2* buildingDefXp2 =
            Definitions::GetBuilding_XP2Definitions().Find(bldg->GetBuildingTypeHash());
        const bool bCoastalCostBuilding = buildingDefXp2 && buildingDefXp2->GetCostMultiplierPerTile() > 0 &&
            buildingDefXp2->GetCostMultiplierPerSeaLevel() > 0;
        if (bCoastalCostBuilding) {
            FixedPoint amount(0);
            int count = 0;
            for (const GameCore::City::Instance& city : m_pPlayer->GetCities()) {
                if (city.GetBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(bldg->GetCollectionIndex())) &&
                    !city.GetBuildings().IsPillaged(static_cast<GameCore::BuildingTypes>(bldg->GetCollectionIndex()))) {
                    amount += FixedPoint(GameCore::Game::Climate::Manager::Get().GetFloodBarrierCostMultiplier(
                        &city, buildingDefXp2->GetCostMultiplierPerTile(), buildingDefXp2->GetCostMultiplierPerSeaLevel()));
                    ++count;
                }
            }
            if (amount > FixedPoint(0)) {
                value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_BUILDING",
                    bldg->GetName(), 1, count);
            }
        } else {
            int iMaintPer = bldg->GetMaintenance();
            if (iMaintPer > 0) {
                int count = stats.GetNumBuildingsOfType(static_cast<GameCore::BuildingTypes>(bldg->GetCollectionIndex()));
                const FixedPoint amount(iMaintPer * count);
                value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_BUILDING",
                    bldg->GetName(), iMaintPer, count);
            }
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b9c120
int Treasury::GetBuildingMaintenance() const {
    return CalculateBuildingMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9c180
TrackedValue Treasury::CalculateDistrictMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto* const& dist : districts) {
        int iMaintPer = dist->GetMaintenance();
        if (iMaintPer <= 0) continue;
        int count = stats.GetNumDistrictsOfType(
            static_cast<GameCore::DistrictTypes>(dist->GetCollectionIndex()), false, false, false);
        const FixedPoint amount(iMaintPer * count);
        value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_DISTRICT", dist->GetName(), iMaintPer, count);
    }
    return value;
}

// Linux XP2 RVA 0x2b9c2b0
int Treasury::GetDistrictMaintenance() const {
    return CalculateDistrictMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9c310
int Treasury::GetUnitMaintenance() const {
    return CalculateUnitMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9c370
int Treasury::GetWMDMaintenance() const {
    return CalculateWMDMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9ae00
void Treasury::DisbandUnit() {
    uint bestCandidateID = 0;
    int iNumPromotionsBestCandidate = 0x7fffffff;
    int iNumChildren = 0x7fffffff;
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        const int iMaintenanceCost = unitDefinitions.At(static_cast<uint>(it->GetType()))->GetMaintenance();
        const int iDiscount = iMaintenanceCost > 0 ? GetMaintDiscountPerUnit() : 0;
        if (iMaintenanceCost > iDiscount) {
            const int iChildren = ObjectPairing::Manager::GetInstance().GetNumChildren(it->GetComponentID());
            if (iChildren < iNumChildren) {
                bestCandidateID = it->GetID();
                iNumChildren = iChildren;
            }
            const int iNumPromotions = it->GetExperience().GetPromotions().size();
            if (iNumPromotions < iNumPromotionsBestCandidate) {
                bestCandidateID = it->GetID();
                iNumPromotionsBestCandidate = iNumPromotions;
            }
        }
    }
    if (bestCandidateID != 0) {
        GameCore::Unit::Instance* pkUnit = GetPlayer().GetUnits().Find(bestCandidateID);
        if (pkUnit) {
            const GameCore::PlotCoord kCoord = pkUnit->GetLocation();
            GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
            Localization::String szSummary;
            szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_DISBANDED_SUMMARY");
            szSummary << GameCore::Unit::CManager::GetTypeName(pkUnit);
            Localization::String szMessage;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DISBANDED_MESSAGE");
            Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0x4d7a243b),
                kCoord, szMessage, szSummary);
        }
    }
}

} // namespace GameCore::Player

#include "GameAttribute.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/WMD.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "Types/Vector.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "AutoVariable/Functions.hpp"
#include "Localization/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "TrackedValue.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24212f0
void Treasury::ChangeGoldDispersalForImprovement(GameCore::ImprovementTypes improvement, GameCore::FixedPoint delta) {
    m_axGoldDispersalChange.edit()[static_cast<long long>(improvement)] += delta;
}

// Linux XP2 RVA 0x2b35590
void Treasury::ChangeGoldRateChange(GameCore::FixedPoint xDelta) {
    SetGoldRateChange(GetGoldRateChange() + xDelta);
}

// Linux XP2 RVA 0x2b99570
Treasury::Treasury(GameCore::Player::Instance * pPlayer)
    : m_syncArchive(*this, "PlayerTreasury", AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_xGoldBalance("m_xGoldBalance", m_syncArchive),
      m_xGoldRateChange("m_xGoldRateChange", m_syncArchive),
      m_xCachedNetIncome("m_xCachedNetIncome", m_syncArchive),
      m_xGoldInterestPercent("m_xGoldInterestPercent", m_syncArchive),
      m_xCachedNetIncomeExcludingTrade("m_xCachedNetIncomeExcludingTrade", m_syncArchive),
      m_iBankruptcyAmenities("m_iBankruptcyAmenities", m_syncArchive),
      m_iMaintDiscountPerUnit("m_iMaintDiscountPerUnit", m_syncArchive),
      m_iUnitUpgradeDiscountPercent("m_iUnitUpgradeDiscountPercent", m_syncArchive),
      m_iMaintDiscountPerWMDModifier("m_iMaintDiscountPerWMDModifier", m_syncArchive),
      m_iLeviedUnitUpgradeDiscountPercent("m_iLeviedUnitUpgradeDiscountPercent", m_syncArchive),
      m_axGoldDispersalChange("m_axGoldDispersalChange", m_syncArchive),
      m_aiGoldDiplomaticDeals("m_aiGoldDiplomaticDeals", m_syncArchive) {}

// Linux XP2 RVA 0x2b99af0
void Treasury::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    Reset();
    m_syncArchive.SetID(pPlayer->IsParticipant()
        ? ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_TREASURY).GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2b99b90
void Treasury::Reset() {
    m_xGoldBalance.edit() = 0;
    m_xGoldRateChange.edit() = 0;
    m_xCachedNetIncomeExcludingTrade.edit() = 0;
    m_xCachedNetIncome = 0;
    m_xGoldInterestPercent = 0;
    m_iMaintDiscountPerUnit.edit() = 0;
    m_iBankruptcyAmenities.edit() = 0;
    m_iUnitUpgradeDiscountPercent.edit() = 0;
    m_iMaintDiscountPerWMDModifier.edit() = 0;
    m_iLeviedUnitUpgradeDiscountPercent.edit() = 0;
    m_axGoldDispersalChange.edit().clear();
    m_axGoldDispersalChange.edit().resize(Definitions::GetImprovementDefinitions().GetCount(), FixedPointT<8>{0});
    m_aiGoldDiplomaticDeals.edit().clear();
}

// Linux XP2 RVA 0x2b99cf0
void Treasury::Uninitialize() {
    m_axGoldDispersalChange.edit().clear();
    m_aiGoldDiplomaticDeals.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b99d30
void Treasury::DoTaxForGold() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x798f719c)) {
        return;
    }
    m_xCachedNetIncome = GetGoldYield();
    m_xCachedNetIncome -= ApplySiphonLosses();
    m_xCachedNetIncome -= GetTotalMaintenance();
    CalculateGoldYieldExcludingTrade();
    ChangeGoldBalance(m_xCachedNetIncome.get());
    if (GetGoldBalance() < FixedPointT<8>{0}) {
        ApplyBankruptcyPenalties();
        SetGoldBalance(FixedPointT<8>{0});
    } else {
        m_iBankruptcyAmenities = 0;
    }
}

// Linux XP2 RVA 0x2b99e90
GameCore::FixedPoint Treasury::GetGoldYield() const {
    return CalculateGoldYield(false).Value();
}

// Linux XP2 RVA 0x2b9a070
GameCore::FixedPoint Treasury::GetTotalMaintenance() const {
    return CalculateTotalMaintenance(false).Value();
}

// Linux XP2 RVA 0x2b9a0c0
GameCore::FixedPoint Treasury::CalculateGoldYieldExcludingTrade() {
    m_xCachedNetIncomeExcludingTrade = GetGoldYield();
    for (const auto& dealId : m_aiGoldDiplomaticDeals.get()) {
        const auto* dealItem = GameCore::Diplomacy::Deal::Manager::GetDealItemByID(dealId.first, dealId.second);
        if (!dealItem) continue;
        if (dealItem->GetToPlayer() == m_pPlayer.operator->()->GetID()) {
            m_xCachedNetIncomeExcludingTrade = m_xCachedNetIncomeExcludingTrade.get() -
                FixedPointT<8>(dealItem->GetAmount());
        } else if (dealItem->GetFromPlayer() == m_pPlayer.operator->()->GetID()) {
            m_xCachedNetIncomeExcludingTrade = m_xCachedNetIncomeExcludingTrade.get() +
                FixedPointT<8>(dealItem->GetAmount());
        }
    }
    return m_xCachedNetIncomeExcludingTrade.get();
}

// Linux XP2 RVA 0x2b9a240
void Treasury::ChangeGoldBalance(GameCore::FixedPoint iDelta) {
    SetGoldBalance(m_xGoldBalance.get().AddClamped(iDelta, nullptr));
}

// Linux XP2 RVA 0x2b9a3a0
void Treasury::SetGoldBalance(GameCore::FixedPoint xNewValue) {
    if (!(m_xGoldBalance.get() != xNewValue)) return;
    m_xGoldBalance = xNewValue;
    Reporting::Event::Send(Reporting::Event::Type(0x20f2116e), static_cast<int>(GetPlayer().GetID()));
    if (Context::Globals::GetGame()) {
        const GameCore::PlayerTypes ePlayer = GetPlayer().GetID();
        const int iBalance = m_xGoldBalance.get().AsInt();
        Context::Globals::GetGame()->GetSignals().OnPlayerTreasuryChanged.Dispatch(ePlayer, iBalance);
    }
}

// Linux XP2 RVA 0x2b9ac30
void Treasury::SetGoldRateChange(GameCore::FixedPoint xNewValue) {
    if (!(GetGoldRateChange() != xNewValue)) return;
    m_xGoldRateChange = xNewValue;
    Reporting::Event::Send(Reporting::Event::Type(0x20f2116e), static_cast<int>(GetPlayer().GetID()));
    if (Context::Globals::GetGame()) {
        const GameCore::PlayerTypes ePlayer = GetPlayer().GetID();
        const int iBalance = m_xGoldBalance.get().AsInt();
        Context::Globals::GetGame()->GetSignals().OnPlayerTreasuryChanged.Dispatch(ePlayer, iBalance);
    }
}

// Linux XP2 RVA 0x2b9ad00
void Treasury::ChangeGoldInterestPercent(GameCore::FixedPoint xPercent) {
    m_xGoldInterestPercent = m_xGoldInterestPercent.get() + xPercent;
    if (m_xGoldInterestPercent.get() >= FixedPointT<8>{0}) return;
    m_xGoldInterestPercent.edit() = 0;
}

// Linux XP2 RVA 0x2b9ad80
void Treasury::MultiplyGoldBalance(GameCore::FixedPoint iDelta) {
    FixedPoint xValue = m_xGoldBalance.get().ScaleByPercentageClamped(FixedPointT<8>{100} + iDelta, nullptr);
    SetGoldBalance(xValue);
}

// Linux XP2 RVA 0x2b9b140
void Treasury::ChangeGoldDiplomaticDeal(uint dealId, uint dealItemId, bool addDeal) {
    const auto dealIdPair = std::make_pair(dealId, dealItemId);
    if (addDeal) {
        m_aiGoldDiplomaticDeals.edit().push_back(dealIdPair);
    } else {
        m_aiGoldDiplomaticDeals.edit().erase(
            std::remove(m_aiGoldDiplomaticDeals.edit().begin(),
                        m_aiGoldDiplomaticDeals.edit().end(), dealIdPair),
            m_aiGoldDiplomaticDeals.edit().end());
    }
    CalculateGoldYieldExcludingTrade();
}

// Linux XP2 RVA 0x2b9b1f0
bool Treasury::CanAffordUnit(uint uiCityID, GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetUnitPurchaseCost(YIELD_GOLD, eUnit, eFormation);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b9b270
bool Treasury::CanAffordBuilding(uint uiCityID, GameCore::BuildingTypes eBuilding) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetBuildingPurchaseCost(YIELD_GOLD, eBuilding);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b9b2f0
bool Treasury::CanAffordPlot(uint uiCityID, GameCore::PlotCoord& location) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetPlotPurchaseCost(location, false);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b9b380
bool Treasury::CanAffordDistrict(uint uiCityID, GameCore::DistrictTypes eDistrict) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetDistrictPurchaseCost(YIELD_GOLD, eDistrict);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b99a40
Treasury::~Treasury() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x206f350
GameCore::FixedPoint Treasury::GetLastIncomeExcludingTrade() const {
    return m_xCachedNetIncomeExcludingTrade.get();
}

// Linux XP2 RVA 0x206f700
GameCore::FixedPoint Treasury::GetGoldBalance() const {
    return m_xGoldBalance.get();
}

// Linux XP2 RVA 0x20a8d60
GameCore::FixedPoint Treasury::GetLastIncome() const {
    return m_xCachedNetIncome.get();
}

// Linux XP2 RVA 0x2421c20
void Treasury::ChangeUnitUpgradeDiscountPercent(int iDelta) {
    SetUnitUpgradeDiscountPercent(m_iUnitUpgradeDiscountPercent.get() + iDelta);
}

// Linux XP2 RVA 0x2422c10
void Treasury::ChangeMaintDiscountPerUnit(int iDelta) {
    SetMaintDiscountPerUnit(m_iMaintDiscountPerUnit.get() + iDelta);
}

// Linux XP2 RVA 0x24290c0
void Treasury::ChangeMaintDiscountPerWMDModifier(int iDelta) {
    m_iMaintDiscountPerWMDModifier = m_iMaintDiscountPerWMDModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242c520
void Treasury::ChangeLeviedUnitUpgradeDiscountPercent(int iDelta) {
    SetLeviedUnitUpgradeDiscountPercent(m_iLeviedUnitUpgradeDiscountPercent.get() + iDelta);
}

// Linux XP2 RVA 0x243b490
void Treasury::SetUnitUpgradeDiscountPercent(int iNewValue) {
    m_iUnitUpgradeDiscountPercent.edit() = iNewValue;
}

// Linux XP2 RVA 0x243b960
void Treasury::SetMaintDiscountPerUnit(int iNewValue) {
    m_iMaintDiscountPerUnit.edit() = iNewValue;
}

// Linux XP2 RVA 0x243ce10
void Treasury::SetLeviedUnitUpgradeDiscountPercent(int iNewValue) {
    m_iLeviedUnitUpgradeDiscountPercent.edit() = iNewValue;
}

// Linux XP2 RVA 0x271a2d0
int Treasury::GetBankruptcyAmenities() const {
    return m_iBankruptcyAmenities.get();
}

// Linux XP2 RVA 0x2b3d410
GameCore::FixedPoint Treasury::GetGoldRateChange() const {
    return m_xGoldRateChange.get();
}

// Linux XP2 RVA 0x2b9c960
GameCore::FixedPoint Treasury::GetGoldInterestPercent() const {
    return m_xGoldInterestPercent.get();
}

// Linux XP2 RVA 0x2bf5460
int Treasury::GetUnitUpgradeDiscountPercent() const {
    return m_iUnitUpgradeDiscountPercent.get();
}

// Linux XP2 RVA 0x2bf5480
int Treasury::GetLeviedUnitUpgradeDiscountPercent() const {
    return m_iLeviedUnitUpgradeDiscountPercent.get();
}

// Linux XP2 RVA 0x263dad0
GameCore::FixedPoint Treasury::GetGoldDispersalForImprovmenet(GameCore::ImprovementTypes improvement) const {
    return m_axGoldDispersalChange.get().at(static_cast<size_t>(improvement));
}

} // namespace GameCore::Player
