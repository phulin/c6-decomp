#include "FixedPointT.inl"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "RecycledIDContainer.inl"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"

#include <algorithm>
#include <functional>

// Linux XP2 RVA 0x2becf00
void GameCore::Rules::Movement::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2bece70
bool Instance::IsKindOf(uint type) const {
    if (type == 0xcd11f644) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bece90
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0xcd11f644;
}

// Linux XP2 RVA 0x2bef000
uint Instance::GetID() const { return 0xcd11f644; }

} // namespace GameCore::Rules::Movement

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becf40
bool Instance::IsInEnemyZOC(GameCore::PlayerTypes player, GameCore::DomainTypes domain,
        GameCore::ReligionTypes religion, GameCore::LayeredPlotCoord location,
        const GameCore::Map::Plot::Instance* final_destination, bool will_be_stacked) {
    const auto& visibility = GameCore::Context::Globals::GetPlayerVisibility(player);
    const auto& map = GameCore::Map::GetInstance();
    const auto& units = map.GetUnits();
    auto& requesting_player = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    const auto& diplomacy = requesting_player.GetDiplomacy();
    const auto layer = location.GetLayerID();
    const auto layer_index = units.GetLayerIDIndex(location.hLayerID);
    bool found_improvement = false;
    // Linux XP2 RVA 0x2beebe0
    auto check_improvement = [&found_improvement, player, location, &diplomacy](
            const GameCore::Map::Plot::Instance* plot) {
        if (found_improvement || plot->GetImprovementType() == GameCore::ImprovementTypes(-1) ||
            plot->GetImprovementOwner() == GameCore::PlayerTypes(-1) || plot->IsImprovementPillaged() ||
            !diplomacy.IsAtWarWith(plot->GetImprovementOwner())) return;
        const auto* definition = GameCore::Definitions::GetImprovementDefinitions().Find(
            static_cast<uint32_t>(plot->GetImprovementType()));
        if (!definition) return;
        if (plot->GetLocation() == static_cast<const GameCore::PlotCoord&>(location)) {
            const auto* property = definition->FindProperty(0x7d27db83u);
            if (property && int(*property) > 0) found_improvement = true;
        } else {
            const auto* property = definition->FindProperty(0x8634aa0fu);
            if (property && int(*property) > 0) found_improvement = true;
        }
    };
    map.IterateNeighbors(location, 1, check_improvement);
    if (found_improvement) return true;
    int found = 0;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* adjacent = map.GetAdjacentPlot(location, GameCore::DirectionTypes(direction));
        if (!adjacent) continue;
        const auto& attributes = adjacent->GetCityAttributes();
        const auto* district = GameCore::City::CManager::GetDistrict(attributes.GetDistrict());
        if (district && district->IsDefensible() && diplomacy.IsAtWarWith(adjacent->GetOwner())) {
            found = true;
            if (adjacent == final_destination && !will_be_stacked) return false;
            continue;
        }
        if (adjacent->IsRiverCrossing(GameCore::Map::Hexspace::Direction::TurnAround(direction)) &&
            !adjacent->IsCity()) continue;
        const auto& occupants = units.GetUnitsByIndex(adjacent->GetX(), adjacent->GetY(), layer_index);
        for (auto it = occupants.begin(); it != occupants.end(); ++it) {
            if (it->GetOwner() == player) continue;
            if (layer != 3 && !diplomacy.IsAtWarWith(it->GetOwner())) continue;
            const auto* unit = GameCore::Unit::CManager::GetUnit(*it);
            if (!unit || unit->IsDead() || unit->IsDelayedDeath() || unit->GetDomain() != domain) continue;
            if (layer == 3) {
                if (unit->GetReligion().GetReligionType() != religion) continue;
            } else if (!unit->ExertsZOC()) {
                continue;
            }
            if (!visibility.IsVisible(unit)) continue;
            found = true;
            if (adjacent == final_destination && !will_be_stacked) return false;
        }
    }
    return (found & 1) != 0;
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
    const auto source = from->GetLocation();
    const auto destination = to->GetLocation();
    return from->IsRiverCrossing(map->GetDirectionToPlot(source, destination));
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
    int territory = -1;
    if (player != GameCore::PlayerTypes(-1) && plot) {
        if (plot->GetOwner() == GameCore::PlayerTypes(-1)) {
            territory = 2;
        } else if (plot->GetOwner() == player) {
            territory = 1;
        } else {
            auto& requesting_player = GameCore::Context::Globals::GetPlayer(player);
            auto& owner_player = GameCore::Context::Globals::GetPlayer(plot->GetOwner());
            if (owner_player.GetInfluence().GetSuzerain() == player) {
                territory = 1;
            } else {
                territory = requesting_player.GetDiplomacy().HasAllied(plot->GetOwner()) ? 1 : 3;
            }
        }
    }
    return GameCore::TerritoryTypes(territory);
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
    const float to_cost = to_route->GetMovementCost();
    const float from_cost = from_route->GetMovementCost();
    const auto* route = to_cost > from_cost ? to_route : from_route;
    const auto movement_cost = GameCore::FixedPoint(route->GetMovementCost());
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
    if (GameCore::Map::IsAdjacentPlotCoord(values.pkToPlot->GetLocation(), values.pkFromPlot->GetLocation(),
            map.GetGridWidth(), map.GetGridHeight(),
            map.IsWrapX(), map.IsWrapY())) return;
    const auto* portal = GameCore::Map::Route::Manager::Get().GetPortalAtPlot(values.pkFromPlot);
    if (!portal || !portal->HasExitAt(values.pkToPlot->GetLocation())) return;
    values.ChangeRegularCost(GameCore::FixedPoint(
        GameCore::Context::Globals::GetParameters()->MOVEMENT_PORTAL_COST()));
}

// Linux XP2 RVA 0x2bed9f0
void Instance::Embarking(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    if (!values.pFormation) return;
    if (!values.pFormation->CanEmbark()) return;
    bool destination_is_water = values.pkToPlot->IsWater();
    if (!destination_is_water) return;
    if (values.pkToPlot->HasCityAttributes()) {
        destination_is_water &= !values.pkToPlot->GetCityAttributes().IsDomainValid(values.pFormation->GetDomain());
    }
    if (!destination_is_water) return;
    if (values.pkFromPlot->IsWater()) return;
    const auto from_type = values.pkFromPlot->GetCityAttributes().GetDistrictType();
    const auto to_type = values.pkToPlot->GetCityAttributes().GetDistrictType();
    bool free_embark = false;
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
        const auto from_type = values.pkFromPlot->GetCityAttributes().GetDistrictType();
        const auto to_type = values.pkToPlot->GetCityAttributes().GetDistrictType();
        bool free_embark = false;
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
    if (!to->IsWater() || !formation->CanEmbark() || !from->IsAdjacentToShallowWater()) return false;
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
    if (!formation->CanEmbark() || (!formation->IsEmbarked() && !override_embarked_check) ||
        !from->IsWater() || !from->IsAdjacentToLand()) return false;
    GameCore::DirectionTypes direction = GameCore::Context::Globals::GetMap()->GetDirectionToPlot(
        from->GetLocation(), to->GetLocation());
    bool is_cliff_crossing = from->IsCliffCrossing(direction);
    if (is_cliff_crossing && !from->IsCity() &&
        !to->IsCity() && !formation->GetIgnoreCliffs()) return false;
    return GameCore::Unit::Placement::IsValidLocation(formation, to->GetLocation(),
        (break_mixed_formation ? 128u : 0u) | 1u, nullptr, 0x7fffffff,
        std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
            const GameCore::Definition::Unit*)>{}) == 1;
}

// Linux XP2 RVA 0x2bee850
bool Instance::IsOccupiedByEnemy(GameCore::PlayerTypes player, int plot_id, bool major_only) {
    auto& owner = GameCore::Context::Globals::GetPlayer(player);
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(plot_id);
    if (!plot) return false;
    const auto& list = map->GetUnits().GetUnits(plot->GetLocation(), uint(0));
    for (auto it = list.begin(); it != list.end(); ++it) {
        const auto* unit = GameCore::Unit::CManager::GetUnit(*it);
        if (!unit || unit->IsDelayedDeath() || !unit->IsCombat()) continue;
        if (!owner.IsAtWarWith(unit->GetOwner())) continue;
        if (major_only && !owner.IsMajor()) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bee230
bool Instance::GetReBaseLocations(const GameCore::Unit::Instance* unit,
        const GameCore::Map::Plot::Instance* current_base,
        eastl::vector<unsigned int, eastl::allocator>& target_plots) {
    if (!unit || !current_base) return false;
    auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    auto& pairing = GameCore::ObjectPairing::Manager::GetInstance();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto& current_location = current_base->GetLocation();
    const auto& visibility = GameCore::Context::Globals::GetPlayerVisibility(unit->GetOwner());
    const auto range = unit->GetMaxMoves() * 2;
    const auto& districts = player.GetDistricts().GetList();
    for (auto it = districts.Begin(); it != districts.End(); it++) {
        if (!it.operator->()->IsComplete() || it.operator->()->IsPillaged() ||
            it.operator->()->IsMarkedForDelete() || it.operator->()->GetCity()->IsDelayedDeath()) continue;
        if (IsOccupiedByEnemy(it.operator->()->GetOwner(), current_base->GetIndex(), true)) continue;
        const auto district_id = it.operator->()->GetComponentID();
        const auto unit_id = unit->GetComponentID();
        if (!(pairing.GetParent(unit_id) == district_id) &&
            it.operator->()->GetAirSlots() <= pairing.GetNumChildren(it.operator->()->GetComponentID())) continue;
        const auto distance = map->GetPlotDistance(it.operator->()->GetLocation(), current_location);
        if (distance > range) continue;
        const auto& district_location = it.operator->()->GetLocation();
        if (district_location == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf)) {
                target_plots.push_back(it.operator->()->GetPlot()->GetIndex());
            }
        } else {
            target_plots.push_back(it.operator->()->GetPlot()->GetIndex());
        }
    }

    const auto& units = player.GetUnits().GetList();
    for (auto it = units.Begin(); it != units.End(); it++) {
        const auto unit_id = unit->GetComponentID();
        if (!(pairing.GetParent(unit_id) == it.operator->()->GetComponentID()) &&
            it.operator->()->GetAirSlots() <= pairing.GetNumChildren(it.operator->()->GetComponentID())) continue;
        if (map->GetPlotDistance(it.operator->()->GetLocation(), current_location) > range) continue;
        if (it.operator->()->GetLocation() == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf)) {
                target_plots.push_back(it.operator->()->GetPlot()->GetIndex());
            }
        } else {
            target_plots.push_back(it.operator->()->GetPlot()->GetIndex());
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
            air_slots <= pairing.GetNumChildren(id)) return;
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

// Linux XP2 RVA 0x2bedff0
GameCore::PlotCoord Instance::GetBestRetreatLocation(const GameCore::Unit::Instance* unit,
        GameCore::Player::CityID offlimits_city) {
    GameCore::PlotCoord best;
    best.SetInvalid();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!unit || !map) return best;
    const auto domain = unit->GetDomain();
    const auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    const auto& districts = player.GetDistricts().GetList();
    int distance = 0x7fffffff;
    for (const auto& district : districts) {
        const auto* plot = district.GetPlot();
        GameCore::Player::CityID city(district.GetOwner(), district.GetCityID());
        if (!plot || plot->GetOwner() != unit->GetOwner() ||
            !(plot->GetLocation() != unit->GetLocation()) ||
            !(city != offlimits_city)) continue;
        const bool is_city = plot->IsCity();
        if (domain != GameCore::DomainTypes(0) && !is_city) continue;
        GameCore::PlotCoord location = plot->GetLocation();
        if (GameCore::Unit::Placement::IsValidLocation(unit, location, 0, nullptr,
                0x7fffffff, std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
                    const GameCore::Definition::Unit*)>{}) != 1) continue;
        int candidate = map->GetPlotDistance(unit->GetLocation(), location);
        if (candidate < distance) {
            best = location;
            distance = candidate;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2bee9c0
bool Instance::CanDropOnLocation(const GameCore::Unit::Instance* unit, const GameCore::PlotCoord location) {
    if (!location.IsValid()) return false;
    auto* map = GameCore::Context::Globals::GetMap();
    const auto& units = map->GetUnits();
    const auto& list = units.GetUnits(location, unit->GetLocationLayer());
    auto it = list.begin();
    if (it == list.end()) return true;
    const auto* other = GameCore::Unit::CManager::GetUnit(*it);
    unsigned int count = 0;
    if (other) {
        if (other->GetOwner() == unit->GetOwner()) {
            count = GameCore::Unit::Placement::AreUnitsOfSameType(unit, other, false);
        } else {
            const auto* definition = other->GetDefinition();
            if (definition && !definition->IsMakeTradeRoute() && !definition->IsSpy()) return false;
        }
    }
    return count < GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
}

} // namespace GameCore::Rules::Movement

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becea0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Movement

// Linux XP2 RVA 0x2becee0
void GameCore::Rules::Movement::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Movement {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2becde0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Movement.cpp",
            48, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bece60
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2beced0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2becef0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2becf10
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Movement
