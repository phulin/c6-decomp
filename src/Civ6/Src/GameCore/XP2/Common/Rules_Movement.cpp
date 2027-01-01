#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Movement_Shared.h"

#include <algorithm>

#include <functional>

namespace GameCore::Rules::Movement {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2becde0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(XP2\Common\Rules_Movement.cpp)", "XP2/Common/Rules_Movement.cpp"),
            48, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bece60
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bece70
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xcd11f644) return true;
    return false;
}

// Linux XP2 RVA 0x2bece90
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0xcd11f644;
}

// Linux XP2 RVA 0x2becea0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2beced0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

} // namespace GameCore::Rules::Movement

// Linux XP2 RVA 0x2becee0
void GameCore::Rules::Movement::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becef0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

} // namespace GameCore::Rules::Movement

// Linux XP2 RVA 0x2becf00
void GameCore::Rules::Movement::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becf10
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2becf40
bool Instance::IsInEnemyZOC(GameCore::PlayerTypes player, GameCore::DomainTypes domain,
        GameCore::ReligionTypes religion, GameCore::LayeredPlotCoord location,
        const GameCore::Map::Plot::Instance* final_destination, bool will_be_stacked) {
    const GameCore::Map::Player::Visibility::Instance& kPlayerVisibility = GameCore::Context::Globals::GetPlayerVisibility(player);
    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const GameCore::Map::UnitContainer& kMapUnits = kMap.GetUnits();
    const GameCore::Player::Instance& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    const GameCore::Player::Diplomacy& kPlayerDiplomacy = kPlayer.GetDiplomacy();

    bool bHasZOC = false;
    const bool bReligiousCheck = location.GetLayerID() == 3;

    const int iMapLayerIndex = kMapUnits.GetLayerIDIndex(location.hLayerID);

    bool bFoundZoC = false;
    // Linux XP2 RVA 0x2beebe0
    auto tilecheck = [&bFoundZoC, player, location, &kPlayerDiplomacy](const GameCore::Map::Plot::Instance* plot) {
        if (bFoundZoC || plot->GetImprovementType() == GameCore::ImprovementTypes(-1) ||
            plot->GetImprovementOwner() == GameCore::PlayerTypes(-1) || plot->IsImprovementPillaged() ||
            !kPlayerDiplomacy.IsAtWarWith(plot->GetImprovementOwner())) return;
        const auto* definition = GameCore::Definitions::GetImprovementDefinitions().Find(
            static_cast<uint32_t>(plot->GetImprovementType()));
        if (!definition) return;
        if (plot->GetLocation() == static_cast<const GameCore::PlotCoord&>(location)) {
            const auto* property = definition->FindProperty(0x7d27db83u);
            if (property && int(*property) > 0) bFoundZoC = true;
        } else {
            const auto* property = definition->FindProperty(0x8634aa0fu);
            if (property && int(*property) > 0) bFoundZoC = true;
        }
    };
    kMap.IterateNeighbors(location, 1, tilecheck);
    if (bFoundZoC) {
        return true;
    }

    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const GameCore::Map::Plot::Instance* pkAdjPlot = kMap.GetAdjacentPlot(location, GameCore::DirectionTypes(iDirection));
        if (pkAdjPlot != nullptr) {
            // An enemy district that can defend itself always exerts a zone of control.
            const GameCore::District::Instance* pkDistrict = GameCore::City::CManager::GetDistrict(pkAdjPlot->GetCityAttributes().GetDistrict());
            if (pkDistrict != nullptr && pkDistrict->IsDefensible() && kPlayerDiplomacy.IsAtWarWith(pkAdjPlot->GetOwner())) {
                if (pkAdjPlot == final_destination && !will_be_stacked) {
                    return false;
                }
                bHasZOC = true;
            } else {
                const GameCore::DirectionTypes eDirection = GameCore::DirectionTypes(GameCore::Map::Hexspace::Direction::TurnAround(iDirection));
                if (!pkAdjPlot->IsRiverCrossing(eDirection) || pkAdjPlot->IsCity()) {
                    const auto& kUnits = kMapUnits.GetUnitsByIndex(pkAdjPlot->GetX(), pkAdjPlot->GetY(), iMapLayerIndex);
                    for (auto itr = kUnits.begin(); itr != kUnits.end(); ++itr) {
                        if (itr->GetOwner() != player && (bReligiousCheck || kPlayerDiplomacy.IsAtWarWith(itr->GetOwner()))) {
                            const GameCore::Unit::Instance* pkEnemyUnit = GameCore::Unit::CManager::GetUnit(*itr);
                            if (pkEnemyUnit != nullptr) {
                                if (!pkEnemyUnit->IsDead() && !pkEnemyUnit->IsDelayedDeath()) {
                                    const GameCore::DomainTypes eEnemyDomain = pkEnemyUnit->GetDomain();
                                    if (eEnemyDomain == domain) {
                                        const bool bCheck = !bReligiousCheck ? pkEnemyUnit->ExertsZOC() : pkEnemyUnit->GetReligion().GetReligionType() != religion;
                                        if (bCheck) {
                                            if (kPlayerVisibility.IsVisible(pkEnemyUnit)) {
                                                if (pkAdjPlot == final_destination && !will_be_stacked) {
                                                    return false;
                                                }
                                                bHasZOC = true;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return bHasZOC;
}

// Linux XP2 RVA 0x2bed340
bool Instance::IsInEnemyZOC(GameCore::PlayerTypes player, GameCore::DomainTypes domain,
        GameCore::ReligionTypes religion, GameCore::LayeredPlotCoord location,
        GameCore::PlotCoord final_destination, bool will_be_stacked) {
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* destination = map->GetPlot(final_destination.x, final_destination.y);
    return IsInEnemyZOC(player, domain, religion, location, destination, will_be_stacked);
}

// Linux XP2 RVA 0x2bed3b0
bool Instance::IsRiverCrossing(const GameCore::Map::Plot::Instance* from,
        const GameCore::Map::Plot::Instance* to) {
    if (!from || !to || from->IsWater() || to->IsWater() || from->IsCity() || to->IsCity()) return false;
    auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    if (from->IsRiverCrossing(map->GetDirectionToPlot(
            from->GetLocation(), to->GetLocation()))) return true;
    return false;
}

// Linux XP2 RVA 0x2bed460
bool Instance::IsBridgeBetweenPlots(const GameCore::Map::Plot::Instance* from,
        const GameCore::Map::Plot::Instance* to) {
    if (from && to) {
        if (!IsRiverCrossing(from, to)) return false;
        const bool fromSupportsBridge = from->IsRoute() && from->IsRouteBridged() && !from->IsRoutePillaged();
        const bool toSupportsBridge = to->IsRoute() && to->IsRouteBridged() && !to->IsRoutePillaged();
        return fromSupportsBridge && toSupportsBridge;
    }
    return false;
}

// Linux XP2 RVA 0x2bed4f0
GameCore::TerritoryTypes Instance::GetDiplomaticTerritory(GameCore::PlayerTypes player,
        const GameCore::Map::Plot::Instance* plot) {
    if (plot && player != GameCore::PlayerTypes(-1)) {
        if (plot->GetOwner() == GameCore::PlayerTypes(-1)) {
            return GameCore::TerritoryTypes(2);
        }
        if (plot->GetOwner() == player) {
            return GameCore::TerritoryTypes(1);
        }
        const auto * kPlayer = GameCore::Context::Globals::FindPlayer(player);
        const auto * kPlotOwner = GameCore::Context::Globals::FindPlayer(plot->GetOwner());
        if (kPlayer && kPlotOwner) {
            const PlayerTypes eSuzerain = kPlotOwner->GetInfluence().GetSuzerain();
            if (player == eSuzerain) {
                return GameCore::TerritoryTypes(1);
            }
            if (kPlayer->GetDiplomacy().HasAllied(plot->GetOwner())) {
                return GameCore::TerritoryTypes(1);
            }
            return GameCore::TerritoryTypes(3);
        }
        return GameCore::TerritoryTypes(2);
    }
    return GameCore::TerritoryTypes(-1);
}

// Linux XP2 RVA 0x2bed5a0
void Instance::ToPlotCity(GameCore::Formation::MovementCost::Values& values) {
    if (values.pkToPlot && values.pkToPlot->IsCity()) {
        values.UpdateSoftMaximumCost(GameCore::FixedPoint(
            GameCore::Context::Globals::GetParameters()->CITY_MOVEMENT_COST()));
    }
}

// Linux XP2 RVA 0x2bed5f0
void Instance::ToPlotTerrain(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot) return;
    const auto* terrain = GameCore::Definitions::GetTerrainDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetTerrainType()));
    if (!terrain) return;
    if (values.pFormation->GetIgnoreCost(GameCore::TerrainTypes(terrain->GetCollectionIndex()))) {
        values.ChangeRegularCost(GameCore::FixedPoint(1));
    } else {
        values.ChangeRegularCost(GameCore::FixedPoint(terrain->GetMovementCost()));
    }
}

// Linux XP2 RVA 0x2bed680
void Instance::ToPlotFeature(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot) return;
    const auto* feature = GameCore::Definitions::GetFeatureDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetFeatureType()));
    if (!feature || values.pFormation->GetIgnoreCost(GameCore::FeatureTypes(feature->GetCollectionIndex()))) return;
    values.ChangeRegularCost(GameCore::FixedPoint(feature->GetMovementChange()));
}

// Linux XP2 RVA 0x2bed700
void Instance::ToPlotImprovement(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot) return;
    const auto* improvement = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetImprovementType()));
    if (!improvement) return;
    values.ChangeRegularCost(GameCore::FixedPoint(improvement->GetMovementChange()));
}

// Linux XP2 RVA 0x2bed760
void Instance::AlongRoute(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    const bool bToRoute = values.pkToPlot->IsRoute() && !values.pkToPlot->IsRoutePillaged();
    const bool bFromRoute = values.pkFromPlot->IsRoute() && !values.pkFromPlot->IsRoutePillaged();
    if (!bToRoute || !bFromRoute) return;
    if (IsRiverCrossing(values.pkFromPlot, values.pkToPlot) &&
        !IsBridgeBetweenPlots(values.pkFromPlot, values.pkToPlot)) return;
    const auto* to_route = GameCore::Definitions::GetRouteDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetRouteType()));
    const auto* from_route = GameCore::Definitions::GetRouteDefinitions().At(
        static_cast<uint32_t>(values.pkFromPlot->GetRouteType()));
    if (!to_route || !from_route) return;
    const auto movement_cost = GameCore::FixedPoint(to_route->GetMovementCost() > from_route->GetMovementCost()
        ? to_route->GetMovementCost() : from_route->GetMovementCost());
    values.UpdateSoftMaximumCost(movement_cost);
}

// Linux XP2 RVA 0x2bed890
void Instance::CrossingRiver(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot || !IsRiverCrossing(values.pkFromPlot, values.pkToPlot) ||
        values.pFormation->GetIgnoreRivers()) return;
    values.ChangeRegularCost(GameCore::FixedPoint(
        GameCore::Context::Globals::GetParameters()->MOVEMENT_RIVER_COST()));
}

// Linux XP2 RVA 0x2bed8f0
void Instance::CrossingPortal(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    const auto& map = GameCore::Map::GetInstance();
    if (GameCore::Map::IsAdjacentPlotCoord(values.pkToPlot->GetLocation(), values.pkFromPlot->GetLocation(), map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY())) return;
    const auto& instance = GameCore::Map::Route::Manager::Get();
    const auto* portal = instance.GetPortalAtPlot(values.pkFromPlot);
    if (!portal || !portal->HasExitAt(values.pkToPlot->GetLocation())) return;
    values.ChangeRegularCost(GameCore::FixedPoint(
        GameCore::Context::Globals::GetParameters()->MOVEMENT_PORTAL_COST()));
}

// Linux XP2 RVA 0x2bed9f0
void Instance::Embarking(GameCore::Formation::MovementCost::Values& values) {
    if (values.pkToPlot && values.pkFromPlot && values.pFormation && values.pFormation->CanEmbark()) {
        bool bToPlotIsWater = values.pkToPlot->IsWater();
        if (bToPlotIsWater && values.pkToPlot->HasCityAttributes()) {
            if (values.pkToPlot->GetCityAttributes().IsDomainValid(values.pFormation->GetDomain()))
                bToPlotIsWater = false;
        }

        const bool bEmbarking = bToPlotIsWater && !values.pkFromPlot->IsWater();
        if (bEmbarking) {
            bool free_embark = false;
            const auto from_type = values.pkFromPlot->GetCityAttributes().GetDistrictType();
            const auto to_type = values.pkToPlot->GetCityAttributes().GetDistrictType();
            if (from_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
                free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
                    static_cast<uint32_t>(from_type))->IsFreeEmbark();
            }
            if (to_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
                free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
                    static_cast<uint32_t>(to_type))->IsFreeEmbark();
            }
            if (!free_embark) free_embark = values.pFormation->GetIgnoreShores();
            if (!free_embark) {
                values.ChangeRegularCost(GameCore::FixedPoint(
                    GameCore::Context::Globals::GetParameters()->MOVEMENT_EMBARK_COST()));
            }
            if (values.xBaseMoves < values.xMovesRemaining) {
                values.ChangeToPlotExitCost(values.xMovesRemaining - values.xBaseMoves);
            }
        }
    }
}

// Linux XP2 RVA 0x2bedbb0
void Instance::Disembarking(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    if (!values.pFormation) return;
    if (!values.pFormation->CanEmbark()) return;
    bool bFromPlotIsWater = values.pkFromPlot->IsWater();
    if (bFromPlotIsWater) {
        if (values.pkFromPlot->HasCityAttributes() &&
            values.pkFromPlot->GetCityAttributes().IsDomainValid(values.pFormation->GetDomain())) {
            bFromPlotIsWater = false;
        }
    }
    const bool bDisembarking = !values.pkToPlot->IsWater() && bFromPlotIsWater;
    if (bDisembarking) {
        bool free_embark = false;
        const auto from_type = values.pkFromPlot->GetCityAttributes().GetDistrictType();
        const auto to_type = values.pkToPlot->GetCityAttributes().GetDistrictType();
        if (from_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
            free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
                static_cast<uint32_t>(from_type))->IsFreeEmbark();
        }
        if (to_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
            free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
                static_cast<uint32_t>(to_type))->IsFreeEmbark();
        }
        if (!free_embark) free_embark = values.pFormation->GetIgnoreShores();
        if (!free_embark) {
            values.ChangeRegularCost(GameCore::FixedPoint(
                GameCore::Context::Globals::GetParameters()->MOVEMENT_EMBARK_COST()));
        }
        if (values.xBaseMoves < values.xMovesRemaining) {
            values.ChangeToPlotExitCost(values.xMovesRemaining - values.xBaseMoves);
        }
    }
}

// Linux XP2 RVA 0x2bedd70
bool Instance::CanEmbarkTo(const GameCore::Formation::Instance* formation,
        const GameCore::Map::Plot::Instance* from, const GameCore::Map::Plot::Instance* to,
        bool override_embarked_check) {
    if (formation->IsEmbarked() && !override_embarked_check) return false;
    if (!to->IsWater()) return false;
    if (!formation->CanEmbark()) return false;
    if (!from->IsAdjacentToShallowWater()) return false;
    GameCore::DirectionTypes direction = GameCore::Context::Globals::GetMap()->GetDirectionToPlot(
        from->GetLocation(), to->GetLocation());
    bool is_cliff_crossing = from->IsCliffCrossing(direction);
    if (is_cliff_crossing && !from->IsCity() &&
        !to->IsCity() && !formation->GetIgnoreCliffs()) return false;
    return GameCore::Unit::Placement::IsValidLocation(formation, to->GetLocation(), 1, nullptr,
        0x7fffffff, std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
            const GameCore::Definition::Unit*)>{}) == 1;
}

// Linux XP2 RVA 0x2bedeb0
bool Instance::CanDisembarkTo(const GameCore::Formation::Instance* formation,
        const GameCore::Map::Plot::Instance* from, const GameCore::Map::Plot::Instance* to,
        bool override_embarked_check, bool break_mixed_formation) {
    if (formation->CanEmbark()) {
        if (formation->IsEmbarked() || override_embarked_check) {
            if (from->IsWater()) {
                if (from->IsAdjacentToLand()) {
                    const GameCore::DirectionTypes direction = GameCore::Context::Globals::GetMap()->GetDirectionToPlot(
                        from->GetLocation(), to->GetLocation());
                    const bool is_cliff_crossing = from->IsCliffCrossing(direction);
                    if (!is_cliff_crossing || from->IsCity() || to->IsCity() || formation->GetIgnoreCliffs()) {
                        return GameCore::Unit::Placement::IsValidLocation(formation, to->GetLocation(),
                            (break_mixed_formation ? 128u : 0u) | 1u, nullptr, 0x7fffffff,
                            std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
                                const GameCore::Definition::Unit*)>{}) == 1;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bedff0
GameCore::PlotCoord Instance::GetBestRetreatLocation(const GameCore::Unit::Instance* unit,
        GameCore::Player::CityID offlimits_city) {
    GameCore::PlotCoord kBestLocation;
    kBestLocation.SetInvalid();
    const GameCore::Map::Instance* const pkMap = GameCore::Context::Globals::GetMap();
    if (unit != nullptr && pkMap != nullptr) {
        const GameCore::DomainTypes eDomain = unit->GetDomain();
        int iBestDistance = INT_MAX;
        const auto& kPlayer = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
        for (const auto& kDistrict : kPlayer.GetDistricts().GetList()) {
            const GameCore::Map::Plot::Instance* const pkPlot = kDistrict.GetPlot();
            GameCore::Player::CityID kDistrictOwnerCityID(kDistrict.GetOwner(), kDistrict.GetCityID());
            if (pkPlot != nullptr && pkPlot->GetOwner() == unit->GetOwner() && pkPlot->GetLocation() != unit->GetLocation() &&
                kDistrictOwnerCityID != offlimits_city) {
                if (pkPlot->IsCity() || eDomain == GameCore::DomainTypes::DOMAIN_SEA) {
                    GameCore::PlotCoord kLocation = pkPlot->GetLocation();
                    if (GameCore::Unit::Placement::IsValidLocation(unit, kLocation, 0, nullptr, INT_MAX, nullptr) == 1) {
                        const int iDistance = pkMap->GetPlotDistance(unit->GetLocation(), kLocation);
                        if (iDistance < iBestDistance) {
                            iBestDistance = iDistance;
                            kBestLocation = kLocation;
                        }
                    }
                }
            }
        }
    }
    return kBestLocation;
}

// Linux XP2 RVA 0x2bee230
bool Instance::GetReBaseLocations(const GameCore::Unit::Instance* unit,
        const GameCore::Map::Plot::Instance* current_base,
        eastl::vector<unsigned int, eastl::allocator>& target_plots) {
    if (!unit) return false;
    if (!current_base) return false;
    auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    auto& pairing = GameCore::ObjectPairing::Manager::GetInstance();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto& current_location = current_base->GetLocation();
    const auto& visibility = GameCore::Context::Globals::GetPlayerVisibility(unit->GetOwner());
    const auto range = unit->GetMaxMoves() * 2;
    const auto& districts = player.GetDistricts().GetList();
    for (auto it = districts.Begin(); it != districts.End(); it++) {
        if (!it->IsComplete() || it->IsPillaged() ||
            it->IsMarkedForDelete() || it->GetCity()->IsDelayedDeath()) continue;
        if (IsOccupiedByEnemy(it->GetOwner(), current_base->GetIndex(), true)) continue;
        if (!(it->GetComponentID() == pairing.GetParent(unit->GetComponentID())) &&
            it->GetAirSlots() - pairing.GetNumChildren(it->GetComponentID()) <= 0) continue;
        const auto distance = map->GetPlotDistance(it->GetLocation(), current_location);
        if (distance > range) continue;
        const auto& district_location = it->GetLocation();
        if (district_location == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf)) {
                target_plots.push_back(it->GetPlot()->GetIndex());
            }
        } else {
            target_plots.push_back(it->GetPlot()->GetIndex());
        }
    }

    const auto& units = player.GetUnits().GetList();
    for (auto it = units.Begin(); it != units.End(); it++) {
        if (!(it->GetComponentID() == pairing.GetParent(unit->GetComponentID())) &&
            it->GetAirSlots() - pairing.GetNumChildren(it->GetComponentID()) <= 0) continue;
        if (map->GetPlotDistance(it->GetLocation(), current_location) > range) continue;
        if (it->GetLocation() == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf)) {
                target_plots.push_back(it->GetPlot()->GetIndex());
            }
        } else {
            target_plots.push_back(it->GetPlot()->GetIndex());
        }
    }

    // Linux XP2 RVA 0x2beedb0
    auto visit = [unit, &target_plots, map, range, &current_location, &player, &pairing, &visibility](
            const GameCore::Map::Plot::Instance* plot) {
        if (!visibility.IsVisible(plot->GetLocation())) return;
        if (map->GetPlotDistance(current_location, plot->GetLocation()) > range) return;
        if (plot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
        if (plot->GetImprovementOwner() != unit->GetOwner() || plot->IsImprovementPillaged()) return;
        if (player.GetImprovements().IsOccupiedByEnemy(static_cast<int>(plot->GetImprovementType()))) return;
        const auto& definition = GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint32_t>(plot->GetImprovementType()));
        const auto air_slots = definition->GetAirSlots();
        if (air_slots <= 0) return;
        const auto id = plot->GetImprovementID();
        if (!(id == pairing.GetParent(unit->GetComponentID())) &&
            air_slots - pairing.GetNumChildren(id) <= 0) return;
        if (plot->GetLocation() == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf))
                target_plots.push_back(plot->GetIndex());
        } else {
            target_plots.push_back(plot->GetIndex());
        }
    };
    map->IterateNeighbors(current_location, range, visit);
    return target_plots.size() != 0;
}

// Linux XP2 RVA 0x2bee9c0
bool Instance::CanDropOnLocation(const GameCore::Unit::Instance* unit, const GameCore::PlotCoord location) {
    if (location.IsValid()) {
        const auto & kPlotUnits = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(location, unit->GetLocationLayer());
        uint iNumSameTypeUnit = 0;
        for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
            const auto * pkLoopUnit = GameCore::Unit::CManager::GetUnit(*itr);
            if (pkLoopUnit) {
                if (pkLoopUnit->GetOwner() == unit->GetOwner()) {
                    if (GameCore::Unit::Placement::AreUnitsOfSameType(unit, pkLoopUnit, false)) {
                        ++iNumSameTypeUnit;
                    }
                } else {
                    const auto * pkUnitDefinition = pkLoopUnit->GetDefinition();
                    if (pkUnitDefinition && !pkUnitDefinition->IsMakeTradeRoute() && !pkUnitDefinition->IsSpy()) {
                        return false;
                    }
                }
            }
            return iNumSameTypeUnit < GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bee850
bool Instance::IsOccupiedByEnemy(GameCore::PlayerTypes player, int plot_id, bool major_only) {
    const auto* owner = GameCore::Context::Globals::FindPlayer(player);
    if (owner) {
        const auto* map = GameCore::Context::Globals::GetMap();
        const auto* plot = map->GetPlot(plot_id);
        if (plot) {
            const auto& list = map->GetUnits().GetUnits(plot->GetLocation(), uint(0));
            for (auto it = list.begin(); it != list.end(); ++it) {
                const auto* unit = GameCore::Unit::CManager::GetUnit(*it);
                if (unit && !unit->IsDelayedDeath() && unit->IsCombat()) {
                    if (owner->IsAtWarWith(unit->GetOwner())) {
                        if (!major_only || owner->IsMajor()) return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GameCore::Rules::Movement
