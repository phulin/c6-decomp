#include "GameCore/Rules/Combat/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Types/Vector.inl"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bdd6b0
int Instance::GetReligiousTerrainBonus(const Map::Plot::Instance* pkDefensePlot) {
    if (!pkDefensePlot) return 0;

    ReligionTypes eReligion = ReligionTypes::NO_RELIGION;
    const Map::UnitContainer& kMapUnits = Map::GetInstance().GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
        const auto& plotUnits = kMapUnits.GetUnitsByIndex(
            pkDefensePlot->GetLocation(), iLayerIndex);
        for (auto unitIt = plotUnits.begin(); unitIt != plotUnits.end(); ++unitIt) {
            const Unit::Instance* plotUnit = Unit::CManager::GetUnit(*unitIt);
            if (plotUnit && plotUnit->GetReligion().GetReligiousStrength() > 0) {
                eReligion = plotUnit->GetReligion().GetReligionType();
                break;
            }
        }
        if (eReligion != ReligionTypes::NO_RELIGION) break;
    }
    if (eReligion == ReligionTypes::NO_RELIGION) return 0;

    int iReturnValue = 0;
    const Player::CityID kOwningCity = pkDefensePlot->GetCityAttributes().GetOwningCity();
    const PlayerTypes eCityOwner = kOwningCity.GetOwner();
    if (eCityOwner != PlayerTypes::NO_PLAYER) {
        const City::Instance* pkCity = Context::Globals::GetPlayer(eCityOwner)
            .GetCities().Find(kOwningCity.GetID());
        if (pkCity && pkCity->GetReligion().GetMajorityReligion() == eReligion) {
            iReturnValue = Context::Globals::GetParameters()
                ->COMBAT_RELIGIOUS_FOLLOWING_CITY_TILE();
            const Game::ReligionData* pkReligion = Game::Religion::Get().GetReligion(eReligion);
            if (pkReligion && pkCity->GetLocation() == pkReligion->m_kHolyCityCoord) {
                iReturnValue = Context::Globals::GetParameters()
                    ->COMBAT_RELIGIOUS_HOLY_CITY_TILE();
            }
        }
    }

    DistrictTypes eHolyDistrict = DistrictTypes::NO_DISTRICT;
    const auto& kDistricts = Definitions::GetDistrictDefinitions();
    for (auto districtIt = kDistricts.begin(); districtIt != kDistricts.end(); ++districtIt) {
        const auto* districtDef = *districtIt;
        if (districtDef->IsAllowsHolyCity()) {
            eHolyDistrict = static_cast<DistrictTypes>(districtDef->GetCollectionIndex());
        }
    }

    int iHolyCityYield = 0;
    if (pkDefensePlot->GetDistrictType() == eHolyDistrict) {
        const Player::DistrictID kDistrictID = pkDefensePlot->GetCityAttributes().GetDistrict();
        if (kDistrictID.IsValid()) {
            const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
            if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() == eReligion) {
                iHolyCityYield = pkDistrict->GetYieldIncludingBuildings(
                    YieldTypes::OLD_YIELD_FAITH);
            }
        }
    }

    int iBestAdjacentHolyCityYield = iHolyCityYield;
    const Map::Instance* pkMap = Context::Globals::GetMap();
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const Map::Plot::Instance* neighbor = pkMap->GetAdjacentPlot(
            pkDefensePlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
        if (!neighbor || neighbor->GetDistrictType() != eHolyDistrict) continue;
        const Player::DistrictID kDistrictID = neighbor->GetCityAttributes().GetDistrict();
        if (!kDistrictID.IsValid()) continue;
        const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
        if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() != eReligion) continue;
        const int iYield = pkDistrict->GetYieldIncludingBuildings(
            YieldTypes::OLD_YIELD_FAITH);
        if (iYield > iBestAdjacentHolyCityYield) iBestAdjacentHolyCityYield = iYield;
    }
    return iReturnValue + iBestAdjacentHolyCityYield;
}

// Linux XP2 RVA 0x2bdb060
FixedPoint Instance::GetTerrainBonus(
    const Map::Plot::Instance* pkDefensePlot,
    const Map::Plot::Instance* pkAttackPlot,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (!pkDefensePlot) return xReturnValue;

    Localization::String szString;
    int iDefenseModifier = 0;
    if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
        iDefenseModifier = GetReligiousTerrainBonus(pkDefensePlot);
        if (pkResults && iDefenseModifier > 0) {
            Localization::String szReligiousText = Localization::Lookup(
                "LOC_COMBAT_PREVIEW_RELIGIOUS_TERRAIN_BONUS_DESC");
            szString = szReligiousText;
            szString << iDefenseModifier;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::TERRAIN, szString);
        }
    } else {
        iDefenseModifier = pkDefensePlot->GetDefenseModifier();
        if (pkResults && iDefenseModifier != 0) {
            if (iDefenseModifier > 0) {
                Localization::String szTerrainText = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_TERRAIN_BONUS_DESC");
                szString = szTerrainText;
            } else {
                Localization::String szTerrainText = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_TERRAIN_PENALTY");
                szString = szTerrainText;
            }
            szString << iDefenseModifier;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::TERRAIN, szString);
        }

        const ImprovementTypes eImprovement = pkDefensePlot->GetImprovementType();
        if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            const auto* improvementDef =
                Definitions::GetImprovementDefinitions().At(static_cast<uint32>(eImprovement));
            const int iImprovementDefenseModifier = improvementDef->GetDefenseModifier();
            if (iImprovementDefenseModifier > 0 &&
                !pkDefensePlot->IsImprovementPillaged()) {
                iDefenseModifier += iImprovementDefenseModifier;
                if (pkResults) {
                    Localization::String szImprovementText = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                    szString = szImprovementText;
                    szString << iImprovementDefenseModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::TERRAIN, szString);
                }
            }
        } else {
            Types::Vector<BuildingTypes, Types::LinearAlloc::Default<1u, 0u>> kBuildingList;
            const Player::CityID kOwningCity =
                pkDefensePlot->GetCityAttributes().GetOwningCity();
            const City::Instance* pkCity = City::CManager::GetCity(kOwningCity);
            if (pkCity) {
                pkCity->GetBuildings().GetBuildingsAtLocation(
                    pkDefensePlot->GetIndex(), kBuildingList);
                for (auto buildingIt = kBuildingList.begin();
                     buildingIt != kBuildingList.end(); ++buildingIt) {
                    const auto* buildingDef =
                        Definitions::GetBuildingDefinitions().At(
                            static_cast<uint32>(*buildingIt));
                    const int iBuildingDefenseModifier = buildingDef->GetDefenseModifier();
                    if (iBuildingDefenseModifier > 0) {
                        iDefenseModifier += iBuildingDefenseModifier;
                        if (pkResults) {
                            Localization::String szBuildingText = Localization::Lookup(
                                "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                            szString = szBuildingText;
                            szString << iBuildingDefenseModifier;
                            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                                ::GameCore::Combat::Member::TERRAIN, szString);
                        }
                    }
                }
            }
        }

        if (pkAttackPlot && eCombatType == CombatTypes::COMBAT_MELEE) {
            const DirectionTypes eDirection = Context::Globals::GetMap()->GetDirectionToPlot(
                pkDefensePlot->GetLocation(), pkAttackPlot->GetLocation());
            if (pkDefensePlot->IsRiverCrossing(eDirection) &&
                (!pkAttacker || !pkAttacker->GetMovementModifiers().CanIgnoreRivers())) {
                const int iRiverDefenseModifier =
                    Context::Globals::GetParameters()->COMBAT_RIVER_DEFENSE();
                iDefenseModifier += iRiverDefenseModifier;
                if (pkResults && iRiverDefenseModifier > 0) {
                    Localization::String szRiverText = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_RIVER_DEFENSE_DESC");
                    szString = szRiverText;
                    szString << iRiverDefenseModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::TERRAIN, szString);
                }
            }
        }
    }

    if (iDefenseModifier != 0) xReturnValue = iDefenseModifier;
    return xReturnValue;
}

} // namespace GameCore::Rules::Combat
