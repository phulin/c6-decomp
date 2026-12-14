#include "c6/movement/movement_effects.hpp"

#include "c6/culture_operations/culture_operations.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/routes/routes.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/stats/stats.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include "c6/trade/trade.hpp"
#include "c6/training.hpp"
#include "c6/unit_activation.hpp"
#include "c6/visibility/visibility.hpp"

#include <stdexcept>

namespace c6::plot_yield {

// Linux XP2 RVA 0x24bf390
const char* Terrain::GetTerrainType() const { return name.c_str(); }

// Linux XP2 RVA 0x1fe6aa0
const char* Feature::GetFeatureType() const { return name.c_str(); }

// Linux XP2 RVA 0x2422b60
bool Feature::IsForest() const { return forest; }

} // namespace c6::plot_yield

namespace c6::movement {
namespace {
using std::int32_t;
using initialization::GrantPlayer;

int32_t negate(int32_t value) {
    return static_cast<int32_t>(0u - static_cast<std::uint32_t>(value));
}
} // namespace

// Linux XP2 RVA 0x234b500
bool AdjustEmbarkedUnitMovement::Initialize(int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234b580
bool AdjustEmbarkedUnitMovement::Apply(GrantPlayer& player) const {
    player.ChangeEmbarkedMovementModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234b5a0
bool AdjustEmbarkedUnitMovement::Remove(GrantPlayer& player) const {
    player.ChangeEmbarkedMovementModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x235b120
bool AdjustUnitSeaMovement::Initialize(int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b1a0
bool AdjustUnitSeaMovement::Apply(Unit& unit) const {
    if (unit.GetDomain() == 0) unit.modifiers.ChangeExtraMoves(amount);
    return true;
}

// Linux XP2 RVA 0x235b1e0
bool AdjustUnitSeaMovement::Remove(Unit& unit) const {
    if (unit.GetDomain() == 0) unit.modifiers.ChangeExtraMoves(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23573f0
bool AdjustUnitExertZoc::Initialize(bool exert) {
    enabled = exert;
    return true;
}

// Linux XP2 RVA 0x2357450
bool AdjustUnitExertZoc::Apply(StartingUnit& unit) const {
    unit.SetExertsZOC(enabled);
    return true;
}

// Linux XP2 RVA 0x2357470
bool AdjustUnitExertZoc::Remove(StartingUnit& unit) const {
    unit.SetExertsZOC(!enabled);
    return true;
}

// Linux XP2 RVA 0x2359260
bool AdjustUnitIgnoreZoc::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x23592d0
bool AdjustUnitIgnoreZoc::Apply(Unit& unit) const {
    unit.SetIgnoreZOC(enabled != 0);
    return true;
}

// Linux XP2 RVA 0x23592f0
bool AdjustUnitIgnoreZoc::Remove(Unit& unit) const {
    unit.SetIgnoreZOC(enabled == 0);
    return true;
}

// Linux XP2 RVA 0x2355350
bool AdjustUnitAttackAndMove::Initialize(bool can_move) {
    enabled = can_move;
    return true;
}

// Linux XP2 RVA 0x23553b0
bool AdjustUnitAttackAndMove::Apply(Unit& unit) const {
    unit.SetCanMoveAfterAttacking(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23553d0
bool AdjustUnitAttackAndMove::Remove(Unit& unit) const {
    unit.SetCanMoveAfterAttacking(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23598f0
bool AdjustUnitMoveAndAttack::Initialize(bool can_attack) {
    enabled = can_attack;
    return true;
}

// Linux XP2 RVA 0x2359950
bool AdjustUnitMoveAndAttack::Apply(StartingUnit& unit) const {
    unit.SetCanAttackAfterMoving(enabled);
    return true;
}

// Linux XP2 RVA 0x2359970
bool AdjustUnitMoveAndAttack::Remove(StartingUnit& unit) const {
    unit.SetCanAttackAfterMoving(!enabled);
    return true;
}

// Linux XP2 RVA 0x235bd30
bool AdjustUnitTradeRoutePlunderImmunity::Initialize(const std::string& domain_type) {
    domain = NameToDomainType(initialization::MakeHash(domain_type.c_str()));
    return true;
}

// Linux XP2 RVA 0x235bde0
bool AdjustUnitTradeRoutePlunderImmunity::Apply(trade::Unit& unit) const {
    unit.IncrementPlunderImmunity(domain);
    return true;
}

// Linux XP2 RVA 0x235be00
bool AdjustUnitTradeRoutePlunderImmunity::Remove(trade::Unit& unit) const {
    unit.DecrementPlunderImmunity(domain);
    return true;
}

// Linux XP2 RVA 0x23a9d70
bool AdjustUnitValidTerrain::Initialize(int32_t terrain_type, bool is_valid) {
    terrain = terrain_type;
    valid = is_valid;
    return terrain != -1;
}

// Linux XP2 RVA 0x23a9e10
bool AdjustUnitValidTerrain::Apply(Unit& unit) const {
    if (valid) unit.RemoveInvalidTerrain(terrain);
    else initialization::StartingGrants::SetInvalidTerrain(unit, terrain);
    return true;
}

// Linux XP2 RVA 0x23a9e30
bool AdjustUnitValidTerrain::Remove(Unit& unit) const {
    if (unit.GetInvalidTerrain(terrain)) unit.RemoveInvalidTerrain(terrain);
    else initialization::StartingGrants::SetInvalidTerrain(unit, terrain);
    return true;
}

// Linux XP2 RVA 0x23fcac0
bool AdjustUnitIgnoreTerrainCost::MatchesTerrain(std::string_view type, const plot_yield::Terrain& row) {
    return type == row.GetTerrainType();
}

// Linux XP2 RVA 0x23fcb30
bool AdjustUnitIgnoreTerrainCost::MatchesFeature(std::string_view type, const plot_yield::Feature& row) {
    return type == row.GetFeatureType();
}

// Linux XP2 RVA 0x2358c20
bool AdjustUnitIgnoreTerrainCost::Initialize(bool enabled, std::string_view type) {
    ignore = enabled;
    terrain = feature = false;
    if (type == "ALL") index = -1;
    else if (type == "FOREST") index = -2;
    else if (type == "HILLS") index = -3;
    else {
        for (const auto& row : definitions.terrains) {
            if (!MatchesTerrain(type, row)) continue;
            index = static_cast<int32_t>(&row - definitions.terrains.data());
            terrain = true;
            return true;
        }
        for (const auto& row : definitions.features) {
            if (!MatchesFeature(type, row)) continue;
            index = static_cast<int32_t>(&row - definitions.features.data());
            feature = true;
            break;
        }
        // Unmatched names leave the previous index in place, including sentinels.
    }
    return true;
}

bool AdjustUnitIgnoreTerrainCost::change(Unit& unit, bool removing) const {
    const bool value = removing ? !ignore : ignore;
    if (index >= 0) {
        if (terrain) unit.SetIgnoreTerrain(index, value);
        else if (feature) unit.SetIgnoreFeature(index, value);
        else return false;
        return true;
    }
    if (index == -1 || index == -3) {
        for (std::size_t i = 0; i < definitions.terrains.size(); ++i) {
            if (index == -1 || definitions.terrains[i].IsHills())
                unit.SetIgnoreTerrain(static_cast<int32_t>(i), value);
        }
    }
    // The ALL removal path exits immediately after the terrain loop.
    if ((index == -1 && !removing) || index == -2) {
        for (std::size_t i = 0; i < definitions.features.size(); ++i) {
            if (index == -1 || definitions.features[i].IsForest())
                unit.SetIgnoreFeature(static_cast<int32_t>(i), value);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2358f10
bool AdjustUnitIgnoreTerrainCost::Apply(Unit& unit) const {
    return change(unit, false);
}

// Linux XP2 RVA 0x23590d0
bool AdjustUnitIgnoreTerrainCost::Remove(Unit& unit) const {
    return change(unit, true);
}

// Linux XP2 RVA 0x26afb70
void SetHiddenVisibility(initialization::Initializer& game, UnitMaintenance* record, bool hidden) {
    if (!record) return;
    auto& unit = record->unit;
    const auto location = unit.location;
    if (!location.IsValid()) {
        record->SetHiddenVisibility(hidden);
        return;
    }
    if (!game.visibility) throw std::logic_error("missing player visibility for placed unit");
    auto& sight = *game.visibility;
    const auto& view = culture_operations::GetLocalPlayerVisibility(game, sight);
    const bool before = view.IsVisible(location) && view.IsVisible(&unit);
    record->SetHiddenVisibility(hidden);
    const auto owner = unit.movement.owner;
    const auto& owner_view = sight.GetVisibility(owner);
    const auto local = game.processor.local_player;
    bool after = true;
    auto state = visibility::State::visible;
    if (local != owner && !owner_view.HasOutgoingVisibilityTo(local)) {
        after = view.IsVisible(location) && view.IsVisible(&unit);
        state = after ? view.GetRevealedState(location) : visibility::State::unknown;
    }
    if (before != after && !sight.AreVisibilityUpdateMessagesDisabled() && sight.effects.report) {
        const NotificationTarget target{static_cast<std::int16_t>(owner), 1, unit.health.id};
        sight.effects.report({0xc1300ee7, local, location, state, -1, 1, visibility::no_source, target});
    }
}

// Linux XP2 RVA 0x23586a0
bool AdjustUnitHiddenVisibility::Initialize(bool value) {
    hidden = value;
    return true;
}

// Linux XP2 RVA 0x2358700
bool AdjustUnitHiddenVisibility::Apply(initialization::Initializer& game, UnitMaintenance* unit) const {
    SetHiddenVisibility(game, unit, hidden);
    return true;
}

// Linux XP2 RVA 0x2358730
bool AdjustUnitHiddenVisibility::Remove(initialization::Initializer& game, UnitMaintenance* unit) const {
    SetHiddenVisibility(game, unit, !hidden);
    return true;
}

// Linux XP2 RVA 0x235b240
bool AdjustUnitSeeHidden::Initialize(bool value) {
    see_hidden = value;
    return true;
}

// Linux XP2 RVA 0x235b2a0
bool AdjustUnitSeeHidden::Apply(unit_sight::Manager& sight, StartingUnit& unit) const {
    // XP2 stores SeeHidden but always selects the first hidden layer here.
    sight.SetSeeHiddenType(unit, 0);
    return true;
}

// Linux XP2 RVA 0x235b2c0
bool AdjustUnitSeeHidden::Remove(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.SetSeeHiddenType(unit, -1);
    return true;
}

// Linux XP2 RVA 0x235b300
bool AdjustUnitSeeThroughFeatures::Initialize(bool can_see) {
    enabled = can_see;
    return true;
}

// Linux XP2 RVA 0x235b370
bool AdjustUnitSeeThroughFeatures::Apply(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.SetCanSeeThroughFeatures(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x235b390
bool AdjustUnitSeeThroughFeatures::Remove(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.SetCanSeeThroughFeatures(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x235b3d0
bool AdjustUnitSeeThroughTerrain::Initialize(bool can_see) {
    enabled = can_see;
    return true;
}

// Linux XP2 RVA 0x235b440
bool AdjustUnitSeeThroughTerrain::Apply(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.SetCanSeeThroughTerrain(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x235b460
bool AdjustUnitSeeThroughTerrain::Remove(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.SetCanSeeThroughTerrain(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x235b4a0
bool AdjustUnitSight::Initialize(int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b520
bool AdjustUnitSight::Apply(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.ChangeSightRange(unit, amount);
    return true;
}

// Linux XP2 RVA 0x235b540
bool AdjustUnitSight::Remove(unit_sight::Manager& sight, StartingUnit& unit) const {
    sight.ChangeSightRange(unit, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2419a70
void AddMountainPortal::AddAt(PlotCoord source, const Map::Plot& plot) const {
    const auto& tile = tiles.plots.at(plot.index);
    if (!stats::IsMountain(tile) && !tile.IsWater(tiles.defs))
        routes.AddPortalAtPlot(plot.GetLocation(), source);
}

// Linux XP2 RVA 0x2419bc0
void AddMountainPortal::RemoveAt(PlotCoord source, const Map::Plot& plot) const {
    if (!stats::IsMountain(tiles.plots.at(plot.index)))
        routes.RemovePortalAtPlot(plot.GetLocation(), source);
}

// Linux XP2 RVA 0x23cc9b0
bool AddMountainPortal::Apply(std::optional<PlotCoord> source) const {
    if (source) tiles.map.IterateNeighbors(*source, 1, [&](const Map::Plot* p) { AddAt(*source, *p); });
    return false;
}

// Linux XP2 RVA 0x23ccac0
bool AddMountainPortal::Remove(std::optional<PlotCoord> source) const {
    if (source) tiles.map.IterateNeighbors(*source, 1, [&](const Map::Plot* p) { RemoveAt(*source, *p); });
    return false;
}

namespace {
// Each grant can run gameplay listeners. Read the next tile after the previous
// callback and preserve repeated neighbors on narrow, wrapping maps.
template<class Matches>
void grant_at_unit(UnitYield world, const StartingUnit& unit, int32_t yield, int32_t amount, Matches matches) {
    if (unit.GetOwner() == -1) return;
    const auto& tiles = world.tiles;
    const auto* center = unit.GetPlot(tiles.map);
    if (!center) throw std::logic_error("yield grant requires a placed unit");
    const auto owner = unit.GetOwner();
    const auto grant = [&](const Map::Plot& plot) {
        if (matches(tiles.plots.at(plot.index))) {
            const auto q8 = static_cast<int32_t>(static_cast<std::uint32_t>(amount) << 8);
            world.grants.GrantYield(owner, yield, q8, tiles.defs.types);
        }
    };
    grant(*center);
    for (int32_t direction = 0; direction < 6; ++direction) {
        if (const auto* plot = tiles.map.GetAdjacentPlot(center->GetLocation(), direction)) grant(*plot);
    }
}
} // namespace

// Linux XP2 RVA 0x236dda0
bool GrantUnitFeatureYield::Initialize(int32_t feature_type, int32_t yield_type, int32_t amount_q8) {
    feature = feature_type;
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236de90
bool GrantUnitFeatureYield::Apply(UnitYield world, const StartingUnit& unit) const {
    grant_at_unit(world, unit, yield, amount, [&](const plot_yield::Plot& tile) {
        return teleport_operations::GetFeatureType(tile) == feature;
    });
    return false;
}

// Linux XP2 RVA 0x236df90
bool GrantUnitFeatureYield::Remove(const StartingUnit&) const { return false; }

// Linux XP2 RVA 0x236e5b0
bool GrantUnitTerrainYield::Initialize(int32_t terrain_type, int32_t yield_type, int32_t amount_q8) {
    terrain = terrain_type;
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236e6a0
bool GrantUnitTerrainYield::Apply(UnitYield world, const StartingUnit& unit) const {
    grant_at_unit(world, unit, yield, amount, [&](const plot_yield::Plot& tile) {
        return tile.GetTerrainType() == terrain;
    });
    return false;
}

// Linux XP2 RVA 0x236e7a0
bool GrantUnitTerrainYield::Remove(const StartingUnit&) const { return false; }

// Linux XP2 RVA 0x236e3b0
bool GrantUnitNaturalWonderYield::Initialize(int32_t yield_type, int32_t amount_q8) {
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236e470
bool GrantUnitNaturalWonderYield::Apply(UnitYield world, const StartingUnit& unit) const {
    grant_at_unit(world, unit, yield, amount, [&](const plot_yield::Plot& tile) {
        return tile.IsNaturalWonder(world.tiles.defs);
    });
    return false;
}

// Linux XP2 RVA 0x236e570
bool GrantUnitNaturalWonderYield::Remove(const StartingUnit&) const { return false; }

// Linux XP2 RVA 0x236e580
bool GrantUnitNaturalWonderYield::SupportsRemove() const { return false; }

} // namespace c6::movement
