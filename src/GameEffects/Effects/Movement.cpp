#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/Movement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <stdexcept>

namespace GameCore::Definition {

// Linux XP2 RVA 0x24bf390
const char* Terrain::GetTerrainType() const { return name.c_str(); }

// Linux XP2 RVA 0x1fe6aa0
const char* Feature::GetFeatureType() const { return name.c_str(); }

// Linux XP2 RVA 0x2422b60
bool Feature::IsForest() const { return forest; }

} // namespace GameCore::Definition

namespace Simulation::Movement {
namespace {
using std::int32_t;

int32_t negate(int32_t value) {
    return static_cast<int32_t>(0u - static_cast<std::uint32_t>(value));
}
} // namespace

Unit& EditMovement(GameEffects::UnitReference unit) {
    return unit->roster->players.at(unit->owner).movement.units.at(unit->id);
}

namespace {
bool set_hidden(GameEffects::UnitReference unit, bool hidden) {
    if (!unit->roster) return false;
    auto& game = unit->roster->game;
    auto* owner = game.players.at(unit->owner).roster;
    auto* upkeep = owner ? owner->manager.upkeep : nullptr;
    auto* activation = upkeep ? upkeep->unit_activation : nullptr;
    if (activation) {
        auto it = activation->units.find(unit->id);
        if (it != activation->units.end()) {
            SetHiddenVisibility(game, &it->second, hidden);
            return true;
        }
    }
    // Newly created units can receive abilities before joining the turn manager.
    TurnUnit turn{EditMovement(unit), unit->health, unit->operations};
    turn.location = unit->GetLocation();
    UnitMaintenance record{turn, unit->ignore_resource_maintenance,
                           unit->hidden_visibility_forfeited, unit->hidden_before_forfeit};
    SetHiddenVisibility(game, &record, hidden);
    unit->hidden_before_forfeit = record.hidden_visibility;
    return true;
}
} // namespace

} // namespace Simulation::Movement

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b500
bool AdjustEmbarkedUnitMovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234b580
bool AdjustEmbarkedUnitMovement::Apply(PlayerReference player) {
    player->EditUnits()->ChangeEmbarkedMovementModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234b5a0
bool AdjustEmbarkedUnitMovement::Remove(PlayerReference player) {
    player->EditUnits()->ChangeEmbarkedMovementModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x235b120
bool AdjustUnitSeaMovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235b1a0
bool AdjustUnitSeaMovement::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    if (Simulation::Movement::EditMovement(unit).GetDomain() == 0)
        unit->EditMovementModifiers().ChangeExtraMoves(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b1e0
bool AdjustUnitSeaMovement::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    if (Simulation::Movement::EditMovement(unit).GetDomain() == 0)
        unit->EditMovementModifiers().ChangeExtraMoves(Simulation::Movement::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23573f0
bool AdjustUnitExertZoc::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Exert = args.GetBooleanValue("Exert", false);
    return true;
}

// Linux XP2 RVA 0x2357450
bool AdjustUnitExertZoc::Apply(UnitReference unit) {
    unit->SetExertsZOC(m_Exert);
    return true;
}

// Linux XP2 RVA 0x2357470
bool AdjustUnitExertZoc::Remove(UnitReference unit) {
    unit->SetExertsZOC(!m_Exert);
    return true;
}

// Linux XP2 RVA 0x2359260
bool AdjustUnitIgnoreZoc::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23592d0
bool AdjustUnitIgnoreZoc::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreZOC(m_Ignore != 0);
    return true;
}

// Linux XP2 RVA 0x23592f0
bool AdjustUnitIgnoreZoc::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetIgnoreZOC(m_Ignore == 0);
    return true;
}

// Linux XP2 RVA 0x2355350
bool AdjustUnitAttackAndMove::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_CanMove = args.GetBooleanValue("CanMove", false);
    return true;
}

// Linux XP2 RVA 0x23553b0
bool AdjustUnitAttackAndMove::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetCanMoveAfterAttacking(m_CanMove ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23553d0
bool AdjustUnitAttackAndMove::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    Simulation::Movement::EditMovement(unit).SetCanMoveAfterAttacking(m_CanMove ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23598f0
bool AdjustUnitMoveAndAttack::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_CanAttack = args.GetBooleanValue("CanAttack", false);
    return true;
}

// Linux XP2 RVA 0x2359950
bool AdjustUnitMoveAndAttack::Apply(UnitReference unit) {
    unit->SetCanAttackAfterMoving(m_CanAttack);
    return true;
}

// Linux XP2 RVA 0x2359970
bool AdjustUnitMoveAndAttack::Remove(UnitReference unit) {
    unit->SetCanAttackAfterMoving(!m_CanAttack);
    return true;
}

// Linux XP2 RVA 0x235bd30
bool AdjustUnitTradeRoutePlunderImmunity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto type = args.GetStringValue("DomainType", "");
    m_DomainType = GameCore::DomainTypes(Simulation::NameToDomainType(GameCore::Utilities::MakeHash(type.c_str())));
    return true;
}

// Linux XP2 RVA 0x235bde0
bool AdjustUnitTradeRoutePlunderImmunity::Apply(UnitReference unit) {
    unit->EditTrade().IncrementPlunderImmunity(static_cast<int>(m_DomainType));
    return true;
}

// Linux XP2 RVA 0x235be00
bool AdjustUnitTradeRoutePlunderImmunity::Remove(UnitReference unit) {
    unit->EditTrade().DecrementPlunderImmunity(static_cast<int>(m_DomainType));
    return true;
}

// Linux XP2 RVA 0x23a9d70
bool AdjustUnitValidTerrain::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Terrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_Valid = args.GetBooleanValue("Valid", false);
    return m_Terrain != GameCore::TerrainTypes(-1);
}

// Linux XP2 RVA 0x23a9e10
bool AdjustUnitValidTerrain::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    auto& move = Simulation::Movement::EditMovement(unit);
    const int terrain = static_cast<int>(m_Terrain);
    if (m_Valid) move.RemoveInvalidTerrain(terrain);
    else Simulation::Initialization::StartingGrants::SetInvalidTerrain(move, terrain);
    return true;
}

// Linux XP2 RVA 0x23a9e30
bool AdjustUnitValidTerrain::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    auto& move = Simulation::Movement::EditMovement(unit);
    const int terrain = static_cast<int>(m_Terrain);
    if (move.GetInvalidTerrain(terrain)) move.RemoveInvalidTerrain(terrain);
    else Simulation::Initialization::StartingGrants::SetInvalidTerrain(move, terrain);
    return true;
}

// Linux XP2 RVA 0x23fcac0
bool AdjustUnitIgnoreTerrainCost::MatchesTerrain(std::string_view type, const GameCore::Definition::Terrain& row) {
    return type == row.GetTerrainType();
}

// Linux XP2 RVA 0x23fcb30
bool AdjustUnitIgnoreTerrainCost::MatchesFeature(std::string_view type, const GameCore::Definition::Feature& row) {
    return type == row.GetFeatureType();
}

// Linux XP2 RVA 0x2358c20
bool AdjustUnitIgnoreTerrainCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    const auto type = args.GetStringValue("Type", "");
    m_IsTerrain = m_IsFeature = false;
    if (type == "ALL") m_Type = -1;
    else if (type == "FOREST") m_Type = -2;
    else if (type == "HILLS") m_Type = -3;
    else {
        for (const auto& row : GameCore::Definitions::GetTerrainDefinitions()) {
            if (!MatchesTerrain(type, *row)) continue;
            m_Type = row->GetCollectionIndex();
            m_IsTerrain = true;
            return true;
        }
        for (const auto& row : GameCore::Definitions::GetFeatureDefinitions()) {
            if (!MatchesFeature(type, *row)) continue;
            m_Type = row->GetCollectionIndex();
            m_IsFeature = true;
            break;
        }
        // Unmatched names leave the previous index in place, including sentinels.
    }
    return true;
}

bool AdjustUnitIgnoreTerrainCost::change(UnitReference unit, bool removing) const {
    if (!unit->roster) return false;
    auto& move = Simulation::Movement::EditMovement(unit);
    const bool value = removing ? !m_Ignore : m_Ignore;
    if (m_Type >= 0) {
        if (m_IsTerrain) move.SetIgnoreTerrain(m_Type, value);
        else if (m_IsFeature) move.SetIgnoreFeature(m_Type, value);
        else return false;
        return true;
    }
    if (m_Type == -1 || m_Type == -3) {
        for (const auto& row : GameCore::Definitions::GetTerrainDefinitions()) {
            if (m_Type == -1 || row->IsHills())
                move.SetIgnoreTerrain(row->GetCollectionIndex(), value);
        }
    }
    // The ALL removal path exits immediately after the terrain loop.
    if ((m_Type == -1 && !removing) || m_Type == -2) {
        for (const auto& row : GameCore::Definitions::GetFeatureDefinitions()) {
            if (m_Type == -1 || row->IsForest())
                move.SetIgnoreFeature(row->GetCollectionIndex(), value);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2358f10
bool AdjustUnitIgnoreTerrainCost::Apply(UnitReference unit) {
    return change(unit, false);
}

// Linux XP2 RVA 0x23590d0
bool AdjustUnitIgnoreTerrainCost::Remove(UnitReference unit) {
    return change(unit, true);
}

} // namespace GameEffects::Effects

namespace Simulation::Movement {

// Linux XP2 RVA 0x26afb70
void SetHiddenVisibility(Initialization::Initializer& game, UnitMaintenance* record, bool hidden) {
    if (!record) return;
    auto& unit = record->unit;
    const auto location = unit.location;
    if (!location.IsValid()) {
        record->SetHiddenVisibility(hidden);
        return;
    }
    if (!game.visibility) throw std::logic_error("missing player visibility for placed unit");
    auto& sight = *game.visibility;
    const auto& view = CultureOperations::GetLocalPlayerVisibility(game, sight);
    const bool before = view.IsVisible(location) && view.IsVisible(&unit);
    record->SetHiddenVisibility(hidden);
    const auto owner = unit.movement.owner;
    const auto& owner_view = sight.GetVisibility(owner);
    const auto local = game.processor.local_player;
    bool after = true;
    auto state = Visibility::State::visible;
    if (local != owner && !owner_view.HasOutgoingVisibilityTo(local)) {
        after = view.IsVisible(location) && view.IsVisible(&unit);
        state = after ? view.GetRevealedState(location) : Visibility::State::unknown;
    }
    if (before != after && !sight.AreVisibilityUpdateMessagesDisabled() && sight.effects.report) {
        const GameCore::Player::ComponentID target{GameCore::PlayerTypes(owner), unit.health.id, GameCore::Player::ComponentID::UNIT};
        sight.effects.report({0xc1300ee7, local, location, state, -1, 1, Visibility::no_source, target});
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23586a0
bool AdjustUnitHiddenVisibility::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bHidden = args.GetBooleanValue("Hidden", false);
    return true;
}

// Linux XP2 RVA 0x2358700
bool AdjustUnitHiddenVisibility::Apply(UnitReference unit) {
    return Simulation::Movement::set_hidden(unit, m_bHidden);
}

// Linux XP2 RVA 0x2358730
bool AdjustUnitHiddenVisibility::Remove(UnitReference unit) {
    return Simulation::Movement::set_hidden(unit, !m_bHidden);
}

// Linux XP2 RVA 0x235b240
bool AdjustUnitSeeHidden::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bSeeHidden = args.GetBooleanValue("SeeHidden", false);
    return true;
}

// Linux XP2 RVA 0x235b2a0
bool AdjustUnitSeeHidden::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    // XP2 stores SeeHidden but always selects the first hidden layer here.
    unit->roster->unit_sight->SetSeeHiddenType(*unit, 0);
    return true;
}

// Linux XP2 RVA 0x235b2c0
bool AdjustUnitSeeHidden::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->SetSeeHiddenType(*unit, -1);
    return true;
}

// Linux XP2 RVA 0x235b300
bool AdjustUnitSeeThroughFeatures::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bCanSee = args.GetBooleanValue("CanSee", false);
    return true;
}

// Linux XP2 RVA 0x235b370
bool AdjustUnitSeeThroughFeatures::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->SetCanSeeThroughFeatures(*unit, m_bCanSee != 0);
    return true;
}

// Linux XP2 RVA 0x235b390
bool AdjustUnitSeeThroughFeatures::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->SetCanSeeThroughFeatures(*unit, m_bCanSee == 0);
    return true;
}

// Linux XP2 RVA 0x235b3d0
bool AdjustUnitSeeThroughTerrain::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bCanSee = args.GetBooleanValue("CanSee", false);
    return true;
}

// Linux XP2 RVA 0x235b440
bool AdjustUnitSeeThroughTerrain::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->SetCanSeeThroughTerrain(*unit, m_bCanSee != 0);
    return true;
}

// Linux XP2 RVA 0x235b460
bool AdjustUnitSeeThroughTerrain::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->SetCanSeeThroughTerrain(*unit, m_bCanSee == 0);
    return true;
}

// Linux XP2 RVA 0x235b4a0
bool AdjustUnitSight::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235b520
bool AdjustUnitSight::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->ChangeSightRange(*unit, m_Amount);
    return true;
}

// Linux XP2 RVA 0x235b540
bool AdjustUnitSight::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->unit_sight) return false;
    unit->roster->unit_sight->ChangeSightRange(*unit, Simulation::Movement::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cc9b0
bool AddMountainPortal::Apply(const ModifierObjectReference& object, int) {
    const auto* plot = object ? object->QueryInterface<IPlotInterface>() : nullptr;
    if (!plot) return false;
    const auto source = plot->GetPlotLocation();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    // Linux XP2 RVA 0x23cca70
    // Linux XP2 RVA 0x2419a50
    // Linux XP2 RVA 0x2419a70
    auto visit = [source](const GameCore::Map::IInstance::Plot* plot) {
        const auto* live = GameCore::Context::Globals::GetMap();
        if (!live) return;
        const auto& tiles = live->GetImprovementYields();
        const auto& tile = tiles.plots.at(plot->index);
        if (Simulation::Stats::IsMountain(tile) || tile.IsWater(tiles.defs)) return;
        if (auto* routes = GameCore::Map::Route::Manager::Edit(live->game))
            routes->AddPortalAtPlot(plot->GetLocation(), source);
    };
    const auto center = plot->GetPlotLocation();
    auto callback = visit;
    map->grid.IterateNeighbors(center, 1, std::move(callback));
    return false;
}

// Linux XP2 RVA 0x23ccac0
bool AddMountainPortal::Remove(const ModifierObjectReference& object, int) {
    const auto* plot = object ? object->QueryInterface<IPlotInterface>() : nullptr;
    if (!plot) return false;
    const auto source = plot->GetPlotLocation();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    // Linux XP2 RVA 0x23ccb80
    // Linux XP2 RVA 0x2419ba0
    // Linux XP2 RVA 0x2419bc0
    auto visit = [source](const GameCore::Map::IInstance::Plot* plot) {
        const auto* live = GameCore::Context::Globals::GetMap();
        if (!live) return;
        const auto& tiles = live->GetImprovementYields();
        const auto& tile = tiles.plots.at(plot->index);
        if (Simulation::Stats::IsMountain(tile)) return;
        if (auto* routes = GameCore::Map::Route::Manager::Edit(live->game))
            routes->RemovePortalAtPlot(plot->GetLocation(), source);
    };
    const auto center = plot->GetPlotLocation();
    auto callback = visit;
    map->grid.IterateNeighbors(center, 1, std::move(callback));
    return false;
}

} // namespace GameEffects::Effects

namespace Simulation::Movement {

namespace {
// Each grant can run gameplay listeners. Read the next tile after the previous
// callback and preserve repeated neighbors on narrow, wrapping maps.
template<class Matches>
void grant_at_unit(Initialization::StartingGrants& grants, const GameCore::Map::Improvement::Yields& tiles,
                    const GameCore::Unit::Instance& unit, int32_t yield, int32_t amount, Matches matches) {
    if (unit.GetOwner() == -1) return;
    const auto* center = unit.GetPlot(tiles.map);
    if (!center) throw std::logic_error("yield grant requires a placed unit");
    const auto owner = unit.GetOwner();
    const auto grant = [&](const GameCore::Map::IInstance::Plot& plot) {
        if (matches(tiles.plots.at(plot.index))) {
            const auto q8 = static_cast<int32_t>(static_cast<std::uint32_t>(amount) << 8);
            grants.GrantYield(owner, yield, q8, tiles.defs.types);
        }
    };
    grant(*center);
    for (int32_t direction = 0; direction < 6; ++direction) {
        if (const auto* plot = tiles.map.GetAdjacentPlot(center->GetLocation(), direction)) grant(*plot);
    }
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236dda0
bool GrantUnitFeatureYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_FeatureType = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236de90
bool GrantUnitFeatureYield::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services || !services->objects) return false;
    const auto& tiles = services->objects->plots;
    Simulation::Movement::grant_at_unit(services->grants, tiles, *unit, int(m_YieldType), m_Amount,
        [&](const Simulation::PlotYield::Plot& tile) { return Simulation::TeleportOperations::GetFeatureType(tile) == int(m_FeatureType); });
    return false;
}

// Linux XP2 RVA 0x236df90
bool GrantUnitFeatureYield::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x236e5b0
bool GrantUnitTerrainYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236e6a0
bool GrantUnitTerrainYield::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services || !services->objects) return false;
    const auto& tiles = services->objects->plots;
    Simulation::Movement::grant_at_unit(services->grants, tiles, *unit, int(m_YieldType), m_Amount,
        [&](const Simulation::PlotYield::Plot& tile) { return tile.GetTerrainType() == int(m_TerrainType); });
    return false;
}

// Linux XP2 RVA 0x236e7a0
bool GrantUnitTerrainYield::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x236e3b0
bool GrantUnitNaturalWonderYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236e470
bool GrantUnitNaturalWonderYield::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services || !services->objects) return false;
    const auto& tiles = services->objects->plots;
    Simulation::Movement::grant_at_unit(services->grants, tiles, *unit, int(m_YieldType), m_Amount,
        [&](const Simulation::PlotYield::Plot& tile) { return tile.IsNaturalWonder(tiles.defs); });
    return false;
}

// Linux XP2 RVA 0x236e570
bool GrantUnitNaturalWonderYield::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x236e580
bool GrantUnitNaturalWonderYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23cc990
const char* AddMountainPortal::GetTypeName() { return "EFFECT_MOUNTAIN_PORTAL"; }

// Linux XP2 RVA 0x23cc9a0
void AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234b4e0
const char* AdjustEmbarkedUnitMovement::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMBARKED_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x234b4f0
void AdjustEmbarkedUnitMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355330
const char* AdjustUnitAttackAndMove::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_AND_MOVE"; }

// Linux XP2 RVA 0x2355340
void AdjustUnitAttackAndMove::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23573d0
const char* AdjustUnitExertZoc::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXERT_ZOC"; }

// Linux XP2 RVA 0x23573e0
void AdjustUnitExertZoc::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358680
const char* AdjustUnitHiddenVisibility::GetTypeName() { return "EFFECT_ADJUST_UNIT_HIDDEN_VISIBILITY"; }

// Linux XP2 RVA 0x2358690
void AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358c00
const char* AdjustUnitIgnoreTerrainCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST"; }

// Linux XP2 RVA 0x2358c10
void AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359240
const char* AdjustUnitIgnoreZoc::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_ZOC"; }

// Linux XP2 RVA 0x2359250
void AdjustUnitIgnoreZoc::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23598d0
const char* AdjustUnitMoveAndAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK"; }

// Linux XP2 RVA 0x23598e0
void AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b100
const char* AdjustUnitSeaMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEA_MOVEMENT"; }

// Linux XP2 RVA 0x235b110
void AdjustUnitSeaMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b220
const char* AdjustUnitSeeHidden::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_HIDDEN"; }

// Linux XP2 RVA 0x235b230
void AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b2e0
const char* AdjustUnitSeeThroughFeatures::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES"; }

// Linux XP2 RVA 0x235b2f0
void AdjustUnitSeeThroughFeatures::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b3b0
const char* AdjustUnitSeeThroughTerrain::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_THROUGH_TERRAIN"; }

// Linux XP2 RVA 0x235b3c0
void AdjustUnitSeeThroughTerrain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235b480
const char* AdjustUnitSight::GetTypeName() { return "EFFECT_ADJUST_UNIT_SIGHT"; }

// Linux XP2 RVA 0x235b490
void AdjustUnitSight::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235bd10
const char* AdjustUnitTradeRoutePlunderImmunity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY"; }

// Linux XP2 RVA 0x235bd20
void AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9cd0
const char* AdjustUnitValidTerrain::GetTypeName() { return "EFFECT_ADJUST_UNIT_VALID_TERRAIN"; }

// Linux XP2 RVA 0x23a9ce0
void AdjustUnitValidTerrain::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Adjusts whether a unit can move into that terraintype.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("TerrainType")
        .ArgumentType("database")
        .DatabaseKind("KIND_TERRAIN")
        .IsRequired();
    info.Argument("Valid")
        .Description("Whether or not the terrain type is valid to move into.")
        .ArgumentType("bool")
        .DefaultValue("False");
}

// Linux XP2 RVA 0x236dd80
const char* GrantUnitFeatureYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_FEATURES"; }

// Linux XP2 RVA 0x236dd90
void GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236e390
const char* GrantUnitNaturalWonderYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_NATURAL_WONDERS"; }

// Linux XP2 RVA 0x236e3a0
void GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236e590
const char* GrantUnitTerrainYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_TERRAINS"; }

// Linux XP2 RVA 0x236e5a0
void GrantUnitTerrainYield::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
