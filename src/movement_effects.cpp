#include "c6/movement_effects.hpp"

#include "c6/culture_operations.hpp"
#include "c6/plot_yield.hpp"
#include "c6/routes.hpp"
#include "c6/starting_grants.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/trade.hpp"
#include "c6/training.hpp"
#include "c6/unit_activation.hpp"
#include "c6/visibility.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AddMountainPortal
// XP2 pending 0x24372c0
c6::movement::AddMountainPortal::~AddMountainPortal() {
    throw "TODO: reconstruct 0x24372c0";
}
// XP2 pending 0x25e1e40
c6::movement::AddMountainPortal::AddMountainPortal() {
    throw "TODO: reconstruct 0x25e1e40";
}
// XP2 pending 0x23cc990
const char * c6::movement::AddMountainPortal::GetTypeName() {
    throw "TODO: reconstruct 0x23cc990";
}
// XP2 pending 0x23cc9a0
void c6::movement::AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cc9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEmbarkedUnitMovement
// XP2 pending 0x2431ac0
c6::movement::AdjustEmbarkedUnitMovement::~AdjustEmbarkedUnitMovement() {
    throw "TODO: reconstruct 0x2431ac0";
}
// XP2 pending 0x2487470
c6::movement::AdjustEmbarkedUnitMovement::AdjustEmbarkedUnitMovement() {
    throw "TODO: reconstruct 0x2487470";
}
// XP2 pending 0x234b4e0
const char * c6::movement::AdjustEmbarkedUnitMovement::GetTypeName() {
    throw "TODO: reconstruct 0x234b4e0";
}
// XP2 pending 0x234b4f0
void c6::movement::AdjustEmbarkedUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234b4f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackAndMove
// XP2 pending 0x2432b90
c6::movement::AdjustUnitAttackAndMove::~AdjustUnitAttackAndMove() {
    throw "TODO: reconstruct 0x2432b90";
}
// XP2 pending 0x24b0680
c6::movement::AdjustUnitAttackAndMove::AdjustUnitAttackAndMove() {
    throw "TODO: reconstruct 0x24b0680";
}
// XP2 pending 0x2355330
const char * c6::movement::AdjustUnitAttackAndMove::GetTypeName() {
    throw "TODO: reconstruct 0x2355330";
}
// XP2 pending 0x2355340
void c6::movement::AdjustUnitAttackAndMove::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExertZoc
// XP2 pending 0x2432f10
c6::movement::AdjustUnitExertZoc::~AdjustUnitExertZoc() {
    throw "TODO: reconstruct 0x2432f10";
}
// XP2 pending 0x24b7cf0
c6::movement::AdjustUnitExertZoc::AdjustUnitExertZoc() {
    throw "TODO: reconstruct 0x24b7cf0";
}
// XP2 pending 0x23573d0
const char * c6::movement::AdjustUnitExertZoc::GetTypeName() {
    throw "TODO: reconstruct 0x23573d0";
}
// XP2 pending 0x23573e0
void c6::movement::AdjustUnitExertZoc::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23573e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHiddenVisibility
// XP2 pending 0x2433140
c6::movement::AdjustUnitHiddenVisibility::~AdjustUnitHiddenVisibility() {
    throw "TODO: reconstruct 0x2433140";
}
// XP2 pending 0x24bd2f0
c6::movement::AdjustUnitHiddenVisibility::AdjustUnitHiddenVisibility() {
    throw "TODO: reconstruct 0x24bd2f0";
}
// XP2 pending 0x2358680
const char * c6::movement::AdjustUnitHiddenVisibility::GetTypeName() {
    throw "TODO: reconstruct 0x2358680";
}
// XP2 pending 0x2358690
void c6::movement::AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreTerrainCost
// XP2 pending 0x2433200
c6::movement::AdjustUnitIgnoreTerrainCost::~AdjustUnitIgnoreTerrainCost() {
    throw "TODO: reconstruct 0x2433200";
}
// XP2 pending 0x24bf330
c6::movement::AdjustUnitIgnoreTerrainCost::AdjustUnitIgnoreTerrainCost() {
    throw "TODO: reconstruct 0x24bf330";
}
// XP2 pending 0x2358c00
const char * c6::movement::AdjustUnitIgnoreTerrainCost::GetTypeName() {
    throw "TODO: reconstruct 0x2358c00";
}
// XP2 pending 0x2358c10
void c6::movement::AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreZoc
// XP2 pending 0x2433220
c6::movement::AdjustUnitIgnoreZoc::~AdjustUnitIgnoreZoc() {
    throw "TODO: reconstruct 0x2433220";
}
// XP2 pending 0x24bf8a0
c6::movement::AdjustUnitIgnoreZoc::AdjustUnitIgnoreZoc() {
    throw "TODO: reconstruct 0x24bf8a0";
}
// XP2 pending 0x2359240
const char * c6::movement::AdjustUnitIgnoreZoc::GetTypeName() {
    throw "TODO: reconstruct 0x2359240";
}
// XP2 pending 0x2359250
void c6::movement::AdjustUnitIgnoreZoc::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMoveAndAttack
// XP2 pending 0x2433330
c6::movement::AdjustUnitMoveAndAttack::~AdjustUnitMoveAndAttack() {
    throw "TODO: reconstruct 0x2433330";
}
// XP2 pending 0x24c1e40
c6::movement::AdjustUnitMoveAndAttack::AdjustUnitMoveAndAttack() {
    throw "TODO: reconstruct 0x24c1e40";
}
// XP2 pending 0x23598d0
const char * c6::movement::AdjustUnitMoveAndAttack::GetTypeName() {
    throw "TODO: reconstruct 0x23598d0";
}
// XP2 pending 0x23598e0
void c6::movement::AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23598e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeaMovement
// XP2 pending 0x2433640
c6::movement::AdjustUnitSeaMovement::~AdjustUnitSeaMovement() {
    throw "TODO: reconstruct 0x2433640";
}
// XP2 pending 0x24c7ad0
c6::movement::AdjustUnitSeaMovement::AdjustUnitSeaMovement() {
    throw "TODO: reconstruct 0x24c7ad0";
}
// XP2 pending 0x235b100
const char * c6::movement::AdjustUnitSeaMovement::GetTypeName() {
    throw "TODO: reconstruct 0x235b100";
}
// XP2 pending 0x235b110
void c6::movement::AdjustUnitSeaMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeHidden
// XP2 pending 0x2433660
c6::movement::AdjustUnitSeeHidden::~AdjustUnitSeeHidden() {
    throw "TODO: reconstruct 0x2433660";
}
// XP2 pending 0x24c8030
c6::movement::AdjustUnitSeeHidden::AdjustUnitSeeHidden() {
    throw "TODO: reconstruct 0x24c8030";
}
// XP2 pending 0x235b220
const char * c6::movement::AdjustUnitSeeHidden::GetTypeName() {
    throw "TODO: reconstruct 0x235b220";
}
// XP2 pending 0x235b230
void c6::movement::AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughFeatures
// XP2 pending 0x2433680
c6::movement::AdjustUnitSeeThroughFeatures::~AdjustUnitSeeThroughFeatures() {
    throw "TODO: reconstruct 0x2433680";
}
// XP2 pending 0x24c8590
c6::movement::AdjustUnitSeeThroughFeatures::AdjustUnitSeeThroughFeatures() {
    throw "TODO: reconstruct 0x24c8590";
}
// XP2 pending 0x235b2e0
const char * c6::movement::AdjustUnitSeeThroughFeatures::GetTypeName() {
    throw "TODO: reconstruct 0x235b2e0";
}
// XP2 pending 0x235b2f0
void c6::movement::AdjustUnitSeeThroughFeatures::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughTerrain
// XP2 pending 0x24336a0
c6::movement::AdjustUnitSeeThroughTerrain::~AdjustUnitSeeThroughTerrain() {
    throw "TODO: reconstruct 0x24336a0";
}
// XP2 pending 0x24c8af0
c6::movement::AdjustUnitSeeThroughTerrain::AdjustUnitSeeThroughTerrain() {
    throw "TODO: reconstruct 0x24c8af0";
}
// XP2 pending 0x235b3b0
const char * c6::movement::AdjustUnitSeeThroughTerrain::GetTypeName() {
    throw "TODO: reconstruct 0x235b3b0";
}
// XP2 pending 0x235b3c0
void c6::movement::AdjustUnitSeeThroughTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSight
// XP2 pending 0x24336c0
c6::movement::AdjustUnitSight::~AdjustUnitSight() {
    throw "TODO: reconstruct 0x24336c0";
}
// XP2 pending 0x24c9050
c6::movement::AdjustUnitSight::AdjustUnitSight() {
    throw "TODO: reconstruct 0x24c9050";
}
// XP2 pending 0x235b480
const char * c6::movement::AdjustUnitSight::GetTypeName() {
    throw "TODO: reconstruct 0x235b480";
}
// XP2 pending 0x235b490
void c6::movement::AdjustUnitSight::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity
// XP2 pending 0x24337c0
c6::movement::AdjustUnitTradeRoutePlunderImmunity::~AdjustUnitTradeRoutePlunderImmunity() {
    throw "TODO: reconstruct 0x24337c0";
}
// XP2 pending 0x24cab60
c6::movement::AdjustUnitTradeRoutePlunderImmunity::AdjustUnitTradeRoutePlunderImmunity() {
    throw "TODO: reconstruct 0x24cab60";
}
// XP2 pending 0x235bd10
const char * c6::movement::AdjustUnitTradeRoutePlunderImmunity::GetTypeName() {
    throw "TODO: reconstruct 0x235bd10";
}
// XP2 pending 0x235bd20
void c6::movement::AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235bd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitValidTerrain
// XP2 pending 0x2436660
c6::movement::AdjustUnitValidTerrain::~AdjustUnitValidTerrain() {
    throw "TODO: reconstruct 0x2436660";
}
// XP2 pending 0x2596e50
c6::movement::AdjustUnitValidTerrain::AdjustUnitValidTerrain() {
    throw "TODO: reconstruct 0x2596e50";
}
// XP2 pending 0x23a9cd0
const char * c6::movement::AdjustUnitValidTerrain::GetTypeName() {
    throw "TODO: reconstruct 0x23a9cd0";
}
// XP2 pending 0x23a9ce0
void c6::movement::AdjustUnitValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitFeatureYield
// XP2 pending 0x2434970
c6::movement::GrantUnitFeatureYield::~GrantUnitFeatureYield() {
    throw "TODO: reconstruct 0x2434970";
}
// XP2 pending 0x24f0510
c6::movement::GrantUnitFeatureYield::GrantUnitFeatureYield() {
    throw "TODO: reconstruct 0x24f0510";
}
// XP2 pending 0x236dd80
const char * c6::movement::GrantUnitFeatureYield::GetTypeName() {
    throw "TODO: reconstruct 0x236dd80";
}
// XP2 pending 0x236dd90
void c6::movement::GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236dd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitNaturalWonderYield
// XP2 pending 0x24349b0
c6::movement::GrantUnitNaturalWonderYield::~GrantUnitNaturalWonderYield() {
    throw "TODO: reconstruct 0x24349b0";
}
// XP2 pending 0x24f0fd0
c6::movement::GrantUnitNaturalWonderYield::GrantUnitNaturalWonderYield() {
    throw "TODO: reconstruct 0x24f0fd0";
}
// XP2 pending 0x236e390
const char * c6::movement::GrantUnitNaturalWonderYield::GetTypeName() {
    throw "TODO: reconstruct 0x236e390";
}
// XP2 pending 0x236e3a0
void c6::movement::GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236e3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTerrainYield
// XP2 pending 0x24349d0
c6::movement::GrantUnitTerrainYield::~GrantUnitTerrainYield() {
    throw "TODO: reconstruct 0x24349d0";
}
// XP2 pending 0x24f1530
c6::movement::GrantUnitTerrainYield::GrantUnitTerrainYield() {
    throw "TODO: reconstruct 0x24f1530";
}
// XP2 pending 0x236e590
const char * c6::movement::GrantUnitTerrainYield::GetTypeName() {
    throw "TODO: reconstruct 0x236e590";
}
// XP2 pending 0x236e5a0
void c6::movement::GrantUnitTerrainYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236e5a0";
}
#endif // XP2 scaffold
