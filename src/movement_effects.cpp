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
    /* XP2 assembly
    0x24372c0: push   rbx
    0x24372c1: mov    rbx,rdi
    0x24372c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24372c9: mov    rdi,rbx
    0x24372cc: pop    rbx
    0x24372cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24372c0";
}
// XP2 pending 0x25e1e40
c6::movement::AddMountainPortal::AddMountainPortal() {
    /* XP2 assembly
    0x25e1e40: push   rbx
    0x25e1e41: mov    rbx,rdi
    0x25e1e44: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25e1e49: mov    rax,QWORD PTR [rip+0x152f448]        # 3b11298 <vtable for GameEffects::Effects::AddMountainPortal+0xb9790>
    0x25e1e50: add    rax,0x10
    0x25e1e54: mov    QWORD PTR [rbx],rax
    0x25e1e57: pop    rbx
    0x25e1e58: ret
    */
    throw "TODO: reconstruct 0x25e1e40";
}
// XP2 pending 0x23cc990
const char * c6::movement::AddMountainPortal::GetTypeName() {
    /* XP2 assembly
    0x23cc990: lea    rax,[rip+0xa471b5]        # 2e13b4c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x209c>
    0x23cc997: ret
    */
    throw "TODO: reconstruct 0x23cc990";
}
// XP2 pending 0x23cc9a0
void c6::movement::AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cc9a0: ret
    */
    throw "TODO: reconstruct 0x23cc9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEmbarkedUnitMovement
// XP2 pending 0x2431ac0
c6::movement::AdjustEmbarkedUnitMovement::~AdjustEmbarkedUnitMovement() {
    /* XP2 assembly
    0x2431ac0: push   rbx
    0x2431ac1: mov    rbx,rdi
    0x2431ac4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ac9: mov    rdi,rbx
    0x2431acc: pop    rbx
    0x2431acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431ac0";
}
// XP2 pending 0x2487470
c6::movement::AdjustEmbarkedUnitMovement::AdjustEmbarkedUnitMovement() {
    /* XP2 assembly
    0x2487470: push   rbx
    0x2487471: mov    rbx,rdi
    0x2487474: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2487479: mov    rax,QWORD PTR [rip+0x1697578]        # 3b1e9f8 <vtable for GameEffects::Effects::AdjustEmbarkedUnitMovement+0xe1870>
    0x2487480: add    rax,0x10
    0x2487484: mov    QWORD PTR [rbx],rax
    0x2487487: pop    rbx
    0x2487488: ret
    */
    throw "TODO: reconstruct 0x2487470";
}
// XP2 pending 0x234b4e0
const char * c6::movement::AdjustEmbarkedUnitMovement::GetTypeName() {
    /* XP2 assembly
    0x234b4e0: lea    rax,[rip+0xb4c5cb]        # 2e97ab2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2382>
    0x234b4e7: ret
    */
    throw "TODO: reconstruct 0x234b4e0";
}
// XP2 pending 0x234b4f0
void c6::movement::AdjustEmbarkedUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b4f0: ret
    */
    throw "TODO: reconstruct 0x234b4f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackAndMove
// XP2 pending 0x2432b90
c6::movement::AdjustUnitAttackAndMove::~AdjustUnitAttackAndMove() {
    /* XP2 assembly
    0x2432b90: push   rbx
    0x2432b91: mov    rbx,rdi
    0x2432b94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b99: mov    rdi,rbx
    0x2432b9c: pop    rbx
    0x2432b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432b90";
}
// XP2 pending 0x24b0680
c6::movement::AdjustUnitAttackAndMove::AdjustUnitAttackAndMove() {
    /* XP2 assembly
    0x24b0680: push   rbx
    0x24b0681: mov    rbx,rdi
    0x24b0684: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b0689: mov    rax,QWORD PTR [rip+0x1664fb8]        # 3b15648 <vtable for GameEffects::Effects::AdjustUnitAttackAndMove+0xd3a10>
    0x24b0690: add    rax,0x10
    0x24b0694: mov    QWORD PTR [rbx],rax
    0x24b0697: pop    rbx
    0x24b0698: ret
    */
    throw "TODO: reconstruct 0x24b0680";
}
// XP2 pending 0x2355330
const char * c6::movement::AdjustUnitAttackAndMove::GetTypeName() {
    /* XP2 assembly
    0x2355330: lea    rax,[rip+0xb436e9]        # 2e98a20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32f0>
    0x2355337: ret
    */
    throw "TODO: reconstruct 0x2355330";
}
// XP2 pending 0x2355340
void c6::movement::AdjustUnitAttackAndMove::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355340: ret
    */
    throw "TODO: reconstruct 0x2355340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExertZoc
// XP2 pending 0x2432f10
c6::movement::AdjustUnitExertZoc::~AdjustUnitExertZoc() {
    /* XP2 assembly
    0x2432f10: push   rbx
    0x2432f11: mov    rbx,rdi
    0x2432f14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f19: mov    rdi,rbx
    0x2432f1c: pop    rbx
    0x2432f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432f10";
}
// XP2 pending 0x24b7cf0
c6::movement::AdjustUnitExertZoc::AdjustUnitExertZoc() {
    /* XP2 assembly
    0x24b7cf0: push   rbx
    0x24b7cf1: mov    rbx,rdi
    0x24b7cf4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b7cf9: mov    rax,QWORD PTR [rip+0x165ad18]        # 3b12a18 <vtable for GameEffects::Effects::AdjustUnitExertZoc+0xd0020>
    0x24b7d00: add    rax,0x10
    0x24b7d04: mov    QWORD PTR [rbx],rax
    0x24b7d07: pop    rbx
    0x24b7d08: ret
    */
    throw "TODO: reconstruct 0x24b7cf0";
}
// XP2 pending 0x23573d0
const char * c6::movement::AdjustUnitExertZoc::GetTypeName() {
    /* XP2 assembly
    0x23573d0: lea    rax,[rip+0xb4198c]        # 2e98d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3633>
    0x23573d7: ret
    */
    throw "TODO: reconstruct 0x23573d0";
}
// XP2 pending 0x23573e0
void c6::movement::AdjustUnitExertZoc::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23573e0: ret
    */
    throw "TODO: reconstruct 0x23573e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHiddenVisibility
// XP2 pending 0x2433140
c6::movement::AdjustUnitHiddenVisibility::~AdjustUnitHiddenVisibility() {
    /* XP2 assembly
    0x2433140: push   rbx
    0x2433141: mov    rbx,rdi
    0x2433144: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433149: mov    rdi,rbx
    0x243314c: pop    rbx
    0x243314d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433140";
}
// XP2 pending 0x24bd2f0
c6::movement::AdjustUnitHiddenVisibility::AdjustUnitHiddenVisibility() {
    /* XP2 assembly
    0x24bd2f0: push   rbx
    0x24bd2f1: mov    rbx,rdi
    0x24bd2f4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bd2f9: mov    rax,QWORD PTR [rip+0x165a4e0]        # 3b177e0 <vtable for GameEffects::Effects::AdjustUnitHiddenVisibility+0xd43e8>
    0x24bd300: add    rax,0x10
    0x24bd304: mov    QWORD PTR [rbx],rax
    0x24bd307: pop    rbx
    0x24bd308: ret
    */
    throw "TODO: reconstruct 0x24bd2f0";
}
// XP2 pending 0x2358680
const char * c6::movement::AdjustUnitHiddenVisibility::GetTypeName() {
    /* XP2 assembly
    0x2358680: lea    rax,[rip+0xb4091b]        # 2e98fa2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3872>
    0x2358687: ret
    */
    throw "TODO: reconstruct 0x2358680";
}
// XP2 pending 0x2358690
void c6::movement::AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358690: ret
    */
    throw "TODO: reconstruct 0x2358690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreTerrainCost
// XP2 pending 0x2433200
c6::movement::AdjustUnitIgnoreTerrainCost::~AdjustUnitIgnoreTerrainCost() {
    /* XP2 assembly
    0x2433200: push   rbx
    0x2433201: mov    rbx,rdi
    0x2433204: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433209: mov    rdi,rbx
    0x243320c: pop    rbx
    0x243320d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433200";
}
// XP2 pending 0x24bf330
c6::movement::AdjustUnitIgnoreTerrainCost::AdjustUnitIgnoreTerrainCost() {
    /* XP2 assembly
    0x24bf330: push   rbx
    0x24bf331: mov    rbx,rdi
    0x24bf334: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bf339: mov    rax,QWORD PTR [rip+0x1651d00]        # 3b11040 <vtable for GameEffects::Effects::AdjustUnitIgnoreTerrainCost+0xcd888>
    0x24bf340: add    rax,0x10
    0x24bf344: mov    QWORD PTR [rbx],rax
    0x24bf347: pop    rbx
    0x24bf348: ret
    */
    throw "TODO: reconstruct 0x24bf330";
}
// XP2 pending 0x2358c00
const char * c6::movement::AdjustUnitIgnoreTerrainCost::GetTypeName() {
    /* XP2 assembly
    0x2358c00: lea    rax,[rip+0xaba688]        # 2e1328f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17df>
    0x2358c07: ret
    */
    throw "TODO: reconstruct 0x2358c00";
}
// XP2 pending 0x2358c10
void c6::movement::AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358c10: ret
    */
    throw "TODO: reconstruct 0x2358c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreZoc
// XP2 pending 0x2433220
c6::movement::AdjustUnitIgnoreZoc::~AdjustUnitIgnoreZoc() {
    /* XP2 assembly
    0x2433220: push   rbx
    0x2433221: mov    rbx,rdi
    0x2433224: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433229: mov    rdi,rbx
    0x243322c: pop    rbx
    0x243322d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433220";
}
// XP2 pending 0x24bf8a0
c6::movement::AdjustUnitIgnoreZoc::AdjustUnitIgnoreZoc() {
    /* XP2 assembly
    0x24bf8a0: push   rbx
    0x24bf8a1: mov    rbx,rdi
    0x24bf8a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bf8a9: mov    rax,QWORD PTR [rip+0x16554e0]        # 3b14d90 <vtable for GameEffects::Effects::AdjustUnitIgnoreZoc+0xd1538>
    0x24bf8b0: add    rax,0x10
    0x24bf8b4: mov    QWORD PTR [rbx],rax
    0x24bf8b7: pop    rbx
    0x24bf8b8: ret
    */
    throw "TODO: reconstruct 0x24bf8a0";
}
// XP2 pending 0x2359240
const char * c6::movement::AdjustUnitIgnoreZoc::GetTypeName() {
    /* XP2 assembly
    0x2359240: lea    rax,[rip+0xaba19c]        # 2e133e3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1933>
    0x2359247: ret
    */
    throw "TODO: reconstruct 0x2359240";
}
// XP2 pending 0x2359250
void c6::movement::AdjustUnitIgnoreZoc::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359250: ret
    */
    throw "TODO: reconstruct 0x2359250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMoveAndAttack
// XP2 pending 0x2433330
c6::movement::AdjustUnitMoveAndAttack::~AdjustUnitMoveAndAttack() {
    /* XP2 assembly
    0x2433330: push   rbx
    0x2433331: mov    rbx,rdi
    0x2433334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433339: mov    rdi,rbx
    0x243333c: pop    rbx
    0x243333d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433330";
}
// XP2 pending 0x24c1e40
c6::movement::AdjustUnitMoveAndAttack::AdjustUnitMoveAndAttack() {
    /* XP2 assembly
    0x24c1e40: push   rbx
    0x24c1e41: mov    rbx,rdi
    0x24c1e44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c1e49: mov    rax,QWORD PTR [rip+0x1651fb0]        # 3b13e00 <vtable for GameEffects::Effects::AdjustUnitMoveAndAttack+0xd0148>
    0x24c1e50: add    rax,0x10
    0x24c1e54: mov    QWORD PTR [rbx],rax
    0x24c1e57: pop    rbx
    0x24c1e58: ret
    */
    throw "TODO: reconstruct 0x24c1e40";
}
// XP2 pending 0x23598d0
const char * c6::movement::AdjustUnitMoveAndAttack::GetTypeName() {
    /* XP2 assembly
    0x23598d0: lea    rax,[rip+0xab9b52]        # 2e13429 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1979>
    0x23598d7: ret
    */
    throw "TODO: reconstruct 0x23598d0";
}
// XP2 pending 0x23598e0
void c6::movement::AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23598e0: ret
    */
    throw "TODO: reconstruct 0x23598e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeaMovement
// XP2 pending 0x2433640
c6::movement::AdjustUnitSeaMovement::~AdjustUnitSeaMovement() {
    /* XP2 assembly
    0x2433640: push   rbx
    0x2433641: mov    rbx,rdi
    0x2433644: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433649: mov    rdi,rbx
    0x243364c: pop    rbx
    0x243364d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433640";
}
// XP2 pending 0x24c7ad0
c6::movement::AdjustUnitSeaMovement::AdjustUnitSeaMovement() {
    /* XP2 assembly
    0x24c7ad0: push   rbx
    0x24c7ad1: mov    rbx,rdi
    0x24c7ad4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7ad9: mov    rax,QWORD PTR [rip+0x1650c18]        # 3b186f8 <vtable for GameEffects::Effects::AdjustUnitSeaMovement+0xd3fb0>
    0x24c7ae0: add    rax,0x10
    0x24c7ae4: mov    QWORD PTR [rbx],rax
    0x24c7ae7: pop    rbx
    0x24c7ae8: ret
    */
    throw "TODO: reconstruct 0x24c7ad0";
}
// XP2 pending 0x235b100
const char * c6::movement::AdjustUnitSeaMovement::GetTypeName() {
    /* XP2 assembly
    0x235b100: lea    rax,[rip+0xab83ff]        # 2e13506 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a56>
    0x235b107: ret
    */
    throw "TODO: reconstruct 0x235b100";
}
// XP2 pending 0x235b110
void c6::movement::AdjustUnitSeaMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b110: ret
    */
    throw "TODO: reconstruct 0x235b110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeHidden
// XP2 pending 0x2433660
c6::movement::AdjustUnitSeeHidden::~AdjustUnitSeeHidden() {
    /* XP2 assembly
    0x2433660: push   rbx
    0x2433661: mov    rbx,rdi
    0x2433664: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433669: mov    rdi,rbx
    0x243366c: pop    rbx
    0x243366d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433660";
}
// XP2 pending 0x24c8030
c6::movement::AdjustUnitSeeHidden::AdjustUnitSeeHidden() {
    /* XP2 assembly
    0x24c8030: push   rbx
    0x24c8031: mov    rbx,rdi
    0x24c8034: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c8039: mov    rax,QWORD PTR [rip+0x1655058]        # 3b1d098 <vtable for GameEffects::Effects::AdjustUnitSeeHidden+0xd88b0>
    0x24c8040: add    rax,0x10
    0x24c8044: mov    QWORD PTR [rbx],rax
    0x24c8047: pop    rbx
    0x24c8048: ret
    */
    throw "TODO: reconstruct 0x24c8030";
}
// XP2 pending 0x235b220
const char * c6::movement::AdjustUnitSeeHidden::GetTypeName() {
    /* XP2 assembly
    0x235b220: lea    rax,[rip+0xb3e1ec]        # 2e99413 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ce3>
    0x235b227: ret
    */
    throw "TODO: reconstruct 0x235b220";
}
// XP2 pending 0x235b230
void c6::movement::AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b230: ret
    */
    throw "TODO: reconstruct 0x235b230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughFeatures
// XP2 pending 0x2433680
c6::movement::AdjustUnitSeeThroughFeatures::~AdjustUnitSeeThroughFeatures() {
    /* XP2 assembly
    0x2433680: push   rbx
    0x2433681: mov    rbx,rdi
    0x2433684: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433689: mov    rdi,rbx
    0x243368c: pop    rbx
    0x243368d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433680";
}
// XP2 pending 0x24c8590
c6::movement::AdjustUnitSeeThroughFeatures::AdjustUnitSeeThroughFeatures() {
    /* XP2 assembly
    0x24c8590: push   rbx
    0x24c8591: mov    rbx,rdi
    0x24c8594: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c8599: mov    rax,QWORD PTR [rip+0x1644be8]        # 3b0d188 <vtable for GameEffects::Effects::AdjustUnitSeeThroughFeatures+0xc8900>
    0x24c85a0: add    rax,0x10
    0x24c85a4: mov    QWORD PTR [rbx],rax
    0x24c85a7: pop    rbx
    0x24c85a8: ret
    */
    throw "TODO: reconstruct 0x24c8590";
}
// XP2 pending 0x235b2e0
const char * c6::movement::AdjustUnitSeeThroughFeatures::GetTypeName() {
    /* XP2 assembly
    0x235b2e0: lea    rax,[rip+0xab804e]        # 2e13335 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1885>
    0x235b2e7: ret
    */
    throw "TODO: reconstruct 0x235b2e0";
}
// XP2 pending 0x235b2f0
void c6::movement::AdjustUnitSeeThroughFeatures::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b2f0: ret
    */
    throw "TODO: reconstruct 0x235b2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughTerrain
// XP2 pending 0x24336a0
c6::movement::AdjustUnitSeeThroughTerrain::~AdjustUnitSeeThroughTerrain() {
    /* XP2 assembly
    0x24336a0: push   rbx
    0x24336a1: mov    rbx,rdi
    0x24336a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24336a9: mov    rdi,rbx
    0x24336ac: pop    rbx
    0x24336ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24336a0";
}
// XP2 pending 0x24c8af0
c6::movement::AdjustUnitSeeThroughTerrain::AdjustUnitSeeThroughTerrain() {
    /* XP2 assembly
    0x24c8af0: push   rbx
    0x24c8af1: mov    rbx,rdi
    0x24c8af4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c8af9: mov    rax,QWORD PTR [rip+0x1640858]        # 3b09358 <vtable for GameEffects::Effects::AdjustUnitSeeThroughTerrain+0xc4a30>
    0x24c8b00: add    rax,0x10
    0x24c8b04: mov    QWORD PTR [rbx],rax
    0x24c8b07: pop    rbx
    0x24c8b08: ret
    */
    throw "TODO: reconstruct 0x24c8af0";
}
// XP2 pending 0x235b3b0
const char * c6::movement::AdjustUnitSeeThroughTerrain::GetTypeName() {
    /* XP2 assembly
    0x235b3b0: lea    rax,[rip+0xb3e08b]        # 2e99442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d12>
    0x235b3b7: ret
    */
    throw "TODO: reconstruct 0x235b3b0";
}
// XP2 pending 0x235b3c0
void c6::movement::AdjustUnitSeeThroughTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b3c0: ret
    */
    throw "TODO: reconstruct 0x235b3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSight
// XP2 pending 0x24336c0
c6::movement::AdjustUnitSight::~AdjustUnitSight() {
    /* XP2 assembly
    0x24336c0: push   rbx
    0x24336c1: mov    rbx,rdi
    0x24336c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24336c9: mov    rdi,rbx
    0x24336cc: pop    rbx
    0x24336cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24336c0";
}
// XP2 pending 0x24c9050
c6::movement::AdjustUnitSight::AdjustUnitSight() {
    /* XP2 assembly
    0x24c9050: push   rbx
    0x24c9051: mov    rbx,rdi
    0x24c9054: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c9059: mov    rax,QWORD PTR [rip+0x163f4d8]        # 3b08538 <vtable for GameEffects::Effects::AdjustUnitSight+0xc3b70>
    0x24c9060: add    rax,0x10
    0x24c9064: mov    QWORD PTR [rbx],rax
    0x24c9067: pop    rbx
    0x24c9068: ret
    */
    throw "TODO: reconstruct 0x24c9050";
}
// XP2 pending 0x235b480
const char * c6::movement::AdjustUnitSight::GetTypeName() {
    /* XP2 assembly
    0x235b480: lea    rax,[rip+0xab809f]        # 2e13526 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a76>
    0x235b487: ret
    */
    throw "TODO: reconstruct 0x235b480";
}
// XP2 pending 0x235b490
void c6::movement::AdjustUnitSight::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b490: ret
    */
    throw "TODO: reconstruct 0x235b490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity
// XP2 pending 0x24337c0
c6::movement::AdjustUnitTradeRoutePlunderImmunity::~AdjustUnitTradeRoutePlunderImmunity() {
    /* XP2 assembly
    0x24337c0: push   rbx
    0x24337c1: mov    rbx,rdi
    0x24337c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24337c9: mov    rdi,rbx
    0x24337cc: pop    rbx
    0x24337cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24337c0";
}
// XP2 pending 0x24cab60
c6::movement::AdjustUnitTradeRoutePlunderImmunity::AdjustUnitTradeRoutePlunderImmunity() {
    /* XP2 assembly
    0x24cab60: push   rbx
    0x24cab61: mov    rbx,rdi
    0x24cab64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cab69: mov    rax,QWORD PTR [rip+0x163f9c8]        # 3b0a538 <vtable for GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity+0xc5850>
    0x24cab70: add    rax,0x10
    0x24cab74: mov    QWORD PTR [rbx],rax
    0x24cab77: pop    rbx
    0x24cab78: ret
    */
    throw "TODO: reconstruct 0x24cab60";
}
// XP2 pending 0x235bd10
const char * c6::movement::AdjustUnitTradeRoutePlunderImmunity::GetTypeName() {
    /* XP2 assembly
    0x235bd10: lea    rax,[rip+0xab72b2]        # 2e12fc9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1519>
    0x235bd17: ret
    */
    throw "TODO: reconstruct 0x235bd10";
}
// XP2 pending 0x235bd20
void c6::movement::AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235bd20: ret
    */
    throw "TODO: reconstruct 0x235bd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitValidTerrain
// XP2 pending 0x2436660
c6::movement::AdjustUnitValidTerrain::~AdjustUnitValidTerrain() {
    /* XP2 assembly
    0x2436660: push   rbx
    0x2436661: mov    rbx,rdi
    0x2436664: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436669: mov    rdi,rbx
    0x243666c: pop    rbx
    0x243666d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436660";
}
// XP2 pending 0x2596e50
c6::movement::AdjustUnitValidTerrain::AdjustUnitValidTerrain() {
    /* XP2 assembly
    0x2596e50: push   rbx
    0x2596e51: mov    rbx,rdi
    0x2596e54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2596e59: mov    rax,QWORD PTR [rip+0x157e778]        # 3b155d8 <vtable for GameEffects::Effects::AdjustUnitValidTerrain+0xc1680>
    0x2596e60: add    rax,0x10
    0x2596e64: mov    QWORD PTR [rbx],rax
    0x2596e67: pop    rbx
    0x2596e68: ret
    */
    throw "TODO: reconstruct 0x2596e50";
}
// XP2 pending 0x23a9cd0
const char * c6::movement::AdjustUnitValidTerrain::GetTypeName() {
    /* XP2 assembly
    0x23a9cd0: lea    rax,[rip+0xaf5235]        # 2e9ef0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97dc>
    0x23a9cd7: ret
    */
    throw "TODO: reconstruct 0x23a9cd0";
}
// XP2 pending 0x23a9ce0
void c6::movement::AdjustUnitValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9ce0: push   rbx
    0x23a9ce1: mov    rbx,rdi
    0x23a9ce4: lea    rsi,[rip+0xaf5242]        # 2e9ef2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97fd>
    0x23a9ceb: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a9cf0: mov    rdi,rbx
    0x23a9cf3: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23a9cf8: lea    rsi,[rip+0xb794bc]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x23a9cff: mov    rdi,rbx
    0x23a9d02: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a9d07: lea    rsi,[rip+0xaee9cf]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23a9d0e: mov    rdi,rax
    0x23a9d11: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a9d16: lea    rsi,[rip+0xaf5247]        # 2e9ef64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9834>
    0x23a9d1d: mov    rdi,rax
    0x23a9d20: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23a9d25: mov    rdi,rax
    0x23a9d28: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23a9d2d: lea    rsi,[rip+0xbd7907]        # 2f8163b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe7b>
    0x23a9d34: mov    rdi,rbx
    0x23a9d37: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a9d3c: lea    rsi,[rip+0xaf522e]        # 2e9ef71 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9841>
    0x23a9d43: mov    rdi,rax
    0x23a9d46: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a9d4b: lea    rsi,[rip+0xaee291]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a9d52: mov    rdi,rax
    0x23a9d55: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a9d5a: lea    rsi,[rip+0xa85b02]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x23a9d61: mov    rdi,rax
    0x23a9d64: pop    rbx
    0x23a9d65: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23a9ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitFeatureYield
// XP2 pending 0x2434970
c6::movement::GrantUnitFeatureYield::~GrantUnitFeatureYield() {
    /* XP2 assembly
    0x2434970: push   rbx
    0x2434971: mov    rbx,rdi
    0x2434974: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434979: mov    rdi,rbx
    0x243497c: pop    rbx
    0x243497d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434970";
}
// XP2 pending 0x24f0510
c6::movement::GrantUnitFeatureYield::GrantUnitFeatureYield() {
    /* XP2 assembly
    0x24f0510: push   rbx
    0x24f0511: mov    rbx,rdi
    0x24f0514: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0519: mov    rax,QWORD PTR [rip+0x1616720]        # 3b06c40 <vtable for GameEffects::Effects::GrantUnitFeatureYield+0xbd6d8>
    0x24f0520: add    rax,0x10
    0x24f0524: mov    QWORD PTR [rbx],rax
    0x24f0527: pop    rbx
    0x24f0528: ret
    */
    throw "TODO: reconstruct 0x24f0510";
}
// XP2 pending 0x236dd80
const char * c6::movement::GrantUnitFeatureYield::GetTypeName() {
    /* XP2 assembly
    0x236dd80: lea    rax,[rip+0xb2d534]        # 2e9b2bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b8b>
    0x236dd87: ret
    */
    throw "TODO: reconstruct 0x236dd80";
}
// XP2 pending 0x236dd90
void c6::movement::GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236dd90: ret
    */
    throw "TODO: reconstruct 0x236dd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitNaturalWonderYield
// XP2 pending 0x24349b0
c6::movement::GrantUnitNaturalWonderYield::~GrantUnitNaturalWonderYield() {
    /* XP2 assembly
    0x24349b0: push   rbx
    0x24349b1: mov    rbx,rdi
    0x24349b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24349b9: mov    rdi,rbx
    0x24349bc: pop    rbx
    0x24349bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24349b0";
}
// XP2 pending 0x24f0fd0
c6::movement::GrantUnitNaturalWonderYield::GrantUnitNaturalWonderYield() {
    /* XP2 assembly
    0x24f0fd0: push   rbx
    0x24f0fd1: mov    rbx,rdi
    0x24f0fd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0fd9: mov    rax,QWORD PTR [rip+0x162a160]        # 3b1b140 <vtable for GameEffects::Effects::GrantUnitNaturalWonderYield+0xd1a98>
    0x24f0fe0: add    rax,0x10
    0x24f0fe4: mov    QWORD PTR [rbx],rax
    0x24f0fe7: pop    rbx
    0x24f0fe8: ret
    */
    throw "TODO: reconstruct 0x24f0fd0";
}
// XP2 pending 0x236e390
const char * c6::movement::GrantUnitNaturalWonderYield::GetTypeName() {
    /* XP2 assembly
    0x236e390: lea    rax,[rip+0xb2cfb9]        # 2e9b350 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c20>
    0x236e397: ret
    */
    throw "TODO: reconstruct 0x236e390";
}
// XP2 pending 0x236e3a0
void c6::movement::GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e3a0: ret
    */
    throw "TODO: reconstruct 0x236e3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTerrainYield
// XP2 pending 0x24349d0
c6::movement::GrantUnitTerrainYield::~GrantUnitTerrainYield() {
    /* XP2 assembly
    0x24349d0: push   rbx
    0x24349d1: mov    rbx,rdi
    0x24349d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24349d9: mov    rdi,rbx
    0x24349dc: pop    rbx
    0x24349dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24349d0";
}
// XP2 pending 0x24f1530
c6::movement::GrantUnitTerrainYield::GrantUnitTerrainYield() {
    /* XP2 assembly
    0x24f1530: push   rbx
    0x24f1531: mov    rbx,rdi
    0x24f1534: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f1539: mov    rax,QWORD PTR [rip+0x16220f8]        # 3b13638 <vtable for GameEffects::Effects::GrantUnitTerrainYield+0xc9ef0>
    0x24f1540: add    rax,0x10
    0x24f1544: mov    QWORD PTR [rbx],rax
    0x24f1547: pop    rbx
    0x24f1548: ret
    */
    throw "TODO: reconstruct 0x24f1530";
}
// XP2 pending 0x236e590
const char * c6::movement::GrantUnitTerrainYield::GetTypeName() {
    /* XP2 assembly
    0x236e590: lea    rax,[rip+0xb2cdea]        # 2e9b381 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c51>
    0x236e597: ret
    */
    throw "TODO: reconstruct 0x236e590";
}
// XP2 pending 0x236e5a0
void c6::movement::GrantUnitTerrainYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e5a0: ret
    */
    throw "TODO: reconstruct 0x236e5a0";
}
#endif // XP2 scaffold
