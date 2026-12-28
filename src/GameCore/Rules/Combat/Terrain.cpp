#include "GameCore/Game/RiverDefense.inl"
#include "GameCore/Unit/IgnoreRivers.inl"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Definition/BuildingDefense.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DistrictHolyCity.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Rules/Combat/Terrain.cpp.h"

namespace GameCore { extern YieldTypes YIELD_FAITH; }

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bdd6b0
int Instance::GetReligiousTerrainBonus(const Map::Plot::Instance* pkDefensePlot) {
    int iReturnValue = 0;
    if (!pkDefensePlot) return iReturnValue;

    ReligionTypes eReligion = ReligionTypes::NO_RELIGION;
    const Map::UnitContainer& kMapUnits = Map::GetInstance().GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
        const auto& plotUnits = kMapUnits.GetUnitsByIndex(
            pkDefensePlot->GetLocation(), iLayerIndex);
        for (const Player::ComponentID unit : plotUnits) {
            const Unit::Instance* plotUnit = Unit::CManager::GetUnit(unit);
            if (plotUnit->GetReligion().GetReligiousStrength() > 0) {
                eReligion = plotUnit->GetReligion().GetReligionType();
                break;
            }
        }
        if (eReligion != ReligionTypes::NO_RELIGION) break;
    }
    if (eReligion == ReligionTypes::NO_RELIGION) return 0;

    const PlayerTypes eCityOwner =
        pkDefensePlot->GetCityAttributes().GetOwningCity().GetOwner();
    if (eCityOwner != PlayerTypes::NO_PLAYER) {
        const uint uiCityID = pkDefensePlot->GetCityAttributes().GetOwningCity().GetID();
        const City::Instance* pkCity =
            Context::Globals::GetPlayer(eCityOwner).GetCities().Find(uiCityID);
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
        if ((*districtIt)->IsAllowsHolyCity()) {
            eHolyDistrict = static_cast<DistrictTypes>((*districtIt)->GetCollectionIndex());
        }
    }

    if (eHolyDistrict != DistrictTypes::NO_DISTRICT) {
        int iHolyCityYield = 0;
        if (pkDefensePlot->GetCityAttributes().GetDistrictType() == eHolyDistrict) {
            const Player::DistrictID kDistrictID = pkDefensePlot->GetCityAttributes().GetDistrict();
            if (kDistrictID.IsValid()) {
                const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
                if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() == eReligion) {
                    iHolyCityYield = pkDistrict->GetYieldIncludingBuildings(YIELD_FAITH);
                }
            }
        }

        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const Map::Plot::Instance* neighbor = Context::Globals::GetMap()->GetAdjacentPlot(
                pkDefensePlot->GetLocation(), static_cast<DirectionTypes>(iDirection));
            if (!neighbor || neighbor->GetCityAttributes().GetDistrictType() != eHolyDistrict) continue;
            const Player::DistrictID kDistrictID = neighbor->GetCityAttributes().GetDistrict();
            if (!kDistrictID.IsValid()) continue;
            const District::Instance* pkDistrict = City::CManager::GetDistrict(kDistrictID);
            if (pkDistrict->GetCity()->GetReligion().GetMajorityReligion() != eReligion) continue;
            const int iYield = pkDistrict->GetYieldIncludingBuildings(YIELD_FAITH);
            if (iYield > iHolyCityYield) iHolyCityYield = iYield;
        }
        iReturnValue += iHolyCityYield;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2bdb060
FixedPoint Instance::GetTerrainBonus(
    const Map::Plot::Instance* pkDefensePlot,
    const Map::Plot::Instance* pkAttackPlot,
    const Unit::Instance* pkAttacker,
    CombatTypes eCombatType,
    ::GameCore::Combat::Results* pkResults) {
    FixedPoint xReturnValue(0);
    if (pkDefensePlot) {
        int iDefenseModifier = 0;
        Localization::String szString;
        if (eCombatType == CombatTypes::COMBAT_RELIGIOUS) {
            iDefenseModifier = GetReligiousTerrainBonus(pkDefensePlot);
            if (pkResults && iDefenseModifier > 0) {
                szString = Localization::Lookup(
                    "LOC_COMBAT_PREVIEW_RELIGIOUS_TERRAIN_BONUS_DESC");
                szString << iDefenseModifier;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::TERRAIN, szString);
            }
        } else {
            iDefenseModifier = pkDefensePlot->GetDefenseModifier();
            if (pkResults && iDefenseModifier != 0) {
                if (iDefenseModifier > 0) {
                    szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_TERRAIN_BONUS_DESC");
                } else {
                    szString = Localization::Lookup(
                        "LOC_COMBAT_PREVIEW_TERRAIN_PENALTY");
                }
                szString << iDefenseModifier;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::TERRAIN, szString);
            }

            if (pkDefensePlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                const auto& improvementDef =
                    Definitions::GetImprovementDefinitions().At(
                        static_cast<uint32>(pkDefensePlot->GetImprovementType()));
                if (improvementDef->GetDefenseModifier() > 0 &&
                    !pkDefensePlot->IsImprovementPillaged()) {
                    iDefenseModifier += improvementDef->GetDefenseModifier();
                    if (pkResults) {
                        szString = Localization::Lookup(
                            "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                        szString << improvementDef->GetDefenseModifier();
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                            ::GameCore::Combat::Member::TERRAIN, szString);
                    }
                }
            } else {
                ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1u, 0u>> kBuildingList;
                const City::Instance* pkCity = City::CManager::GetCity(
                    pkDefensePlot->GetCityAttributes().GetOwningCity());
                if (pkCity) {
                    pkCity->GetBuildings().GetBuildingsAtLocation(
                        pkDefensePlot->GetIndex(), kBuildingList);
                    for (const BuildingTypes it : kBuildingList) {
                        const BuildingTypes eBuilding = it;
                        const auto& buildingDef =
                            Definitions::GetBuildingDefinitions().At(
                                static_cast<uint32>(eBuilding));
                        if (buildingDef->GetDefenseModifier() > 0) {
                            iDefenseModifier += buildingDef->GetDefenseModifier();
                            if (pkResults) {
                                szString = Localization::Lookup(
                                    "LOC_COMBAT_PREVIEW_DEFENSIVE_IMPROVEMENT_BONUS_DESC");
                                szString << iDefenseModifier;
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
                if (pkDefensePlot->IsRiverCrossing(eDirection)) {
                    int iRiverDefenseModifier;
                    if (pkAttacker && pkAttacker->GetMovementModifiers().CanIgnoreRivers()) {
                        iRiverDefenseModifier = 0;
                    } else {
                        iRiverDefenseModifier = Context::Globals::GetParameters()->COMBAT_RIVER_DEFENSE();
                    }
                    iDefenseModifier += iRiverDefenseModifier;
                    if (pkResults && iRiverDefenseModifier > 0) {
                        Localization::String szRiverText = Localization::Lookup(
                            "LOC_COMBAT_PREVIEW_RIVER_DEFENSE_DESC");
                        szRiverText << iRiverDefenseModifier;
                        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                            ::GameCore::Combat::Member::TERRAIN, szRiverText);
                    }
                }
            }
        }

        if (iDefenseModifier != 0) xReturnValue = iDefenseModifier;
    }
    return xReturnValue;
}

} // namespace GameCore::Rules::Combat
