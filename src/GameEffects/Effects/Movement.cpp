#include "GameEffects/Effects/Movement.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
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
using Initialization::GrantPlayer;

int32_t negate(int32_t value) {
    return static_cast<int32_t>(0u - static_cast<std::uint32_t>(value));
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b500
bool AdjustEmbarkedUnitMovement::Initialize(int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234b580
bool AdjustEmbarkedUnitMovement::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeEmbarkedMovementModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234b5a0
bool AdjustEmbarkedUnitMovement::Remove(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeEmbarkedMovementModifier(Simulation::Movement::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235b120
bool AdjustUnitSeaMovement::Initialize(int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b1a0
bool AdjustUnitSeaMovement::Apply(Simulation::Movement::Unit& unit) const {
    if (unit.GetDomain() == 0) unit.modifiers.ChangeExtraMoves(amount);
    return true;
}

// Linux XP2 RVA 0x235b1e0
bool AdjustUnitSeaMovement::Remove(Simulation::Movement::Unit& unit) const {
    if (unit.GetDomain() == 0) unit.modifiers.ChangeExtraMoves(Simulation::Movement::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23573f0
bool AdjustUnitExertZoc::Initialize(bool exert) {
    enabled = exert;
    return true;
}

// Linux XP2 RVA 0x2357450
bool AdjustUnitExertZoc::Apply(GameCore::Unit::Instance& unit) const {
    unit.SetExertsZOC(enabled);
    return true;
}

// Linux XP2 RVA 0x2357470
bool AdjustUnitExertZoc::Remove(GameCore::Unit::Instance& unit) const {
    unit.SetExertsZOC(!enabled);
    return true;
}

// Linux XP2 RVA 0x2359260
bool AdjustUnitIgnoreZoc::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x23592d0
bool AdjustUnitIgnoreZoc::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreZOC(enabled != 0);
    return true;
}

// Linux XP2 RVA 0x23592f0
bool AdjustUnitIgnoreZoc::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreZOC(enabled == 0);
    return true;
}

// Linux XP2 RVA 0x2355350
bool AdjustUnitAttackAndMove::Initialize(bool can_move) {
    enabled = can_move;
    return true;
}

// Linux XP2 RVA 0x23553b0
bool AdjustUnitAttackAndMove::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetCanMoveAfterAttacking(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23553d0
bool AdjustUnitAttackAndMove::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetCanMoveAfterAttacking(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23598f0
bool AdjustUnitMoveAndAttack::Initialize(bool can_attack) {
    enabled = can_attack;
    return true;
}

// Linux XP2 RVA 0x2359950
bool AdjustUnitMoveAndAttack::Apply(GameCore::Unit::Instance& unit) const {
    unit.SetCanAttackAfterMoving(enabled);
    return true;
}

// Linux XP2 RVA 0x2359970
bool AdjustUnitMoveAndAttack::Remove(GameCore::Unit::Instance& unit) const {
    unit.SetCanAttackAfterMoving(!enabled);
    return true;
}

// Linux XP2 RVA 0x235bd30
bool AdjustUnitTradeRoutePlunderImmunity::Initialize(const std::string& domain_type) {
    domain = Simulation::NameToDomainType(GameCore::Utilities::MakeHash(domain_type.c_str()));
    return true;
}

// Linux XP2 RVA 0x235bde0
bool AdjustUnitTradeRoutePlunderImmunity::Apply(GameCore::Unit::Trade& unit) const {
    unit.IncrementPlunderImmunity(domain);
    return true;
}

// Linux XP2 RVA 0x235be00
bool AdjustUnitTradeRoutePlunderImmunity::Remove(GameCore::Unit::Trade& unit) const {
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
bool AdjustUnitValidTerrain::Apply(Simulation::Movement::Unit& unit) const {
    if (valid) unit.RemoveInvalidTerrain(terrain);
    else Simulation::Initialization::StartingGrants::SetInvalidTerrain(unit, terrain);
    return true;
}

// Linux XP2 RVA 0x23a9e30
bool AdjustUnitValidTerrain::Remove(Simulation::Movement::Unit& unit) const {
    if (unit.GetInvalidTerrain(terrain)) unit.RemoveInvalidTerrain(terrain);
    else Simulation::Initialization::StartingGrants::SetInvalidTerrain(unit, terrain);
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

bool AdjustUnitIgnoreTerrainCost::change(Simulation::Movement::Unit& unit, bool removing) const {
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
bool AdjustUnitIgnoreTerrainCost::Apply(Simulation::Movement::Unit& unit) const {
    return change(unit, false);
}

// Linux XP2 RVA 0x23590d0
bool AdjustUnitIgnoreTerrainCost::Remove(Simulation::Movement::Unit& unit) const {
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
        const GameCore::Player::ComponentID target{static_cast<std::int16_t>(owner), 1, unit.health.id};
        sight.effects.report({0xc1300ee7, local, location, state, -1, 1, Visibility::no_source, target});
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23586a0
bool AdjustUnitHiddenVisibility::Initialize(bool value) {
    hidden = value;
    return true;
}

// Linux XP2 RVA 0x2358700
bool AdjustUnitHiddenVisibility::Apply(Simulation::Initialization::Initializer& game, Simulation::UnitMaintenance* unit) const {
    Simulation::Movement::SetHiddenVisibility(game, unit, hidden);
    return true;
}

// Linux XP2 RVA 0x2358730
bool AdjustUnitHiddenVisibility::Remove(Simulation::Initialization::Initializer& game, Simulation::UnitMaintenance* unit) const {
    Simulation::Movement::SetHiddenVisibility(game, unit, !hidden);
    return true;
}

// Linux XP2 RVA 0x235b240
bool AdjustUnitSeeHidden::Initialize(bool value) {
    see_hidden = value;
    return true;
}

// Linux XP2 RVA 0x235b2a0
bool AdjustUnitSeeHidden::Apply(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    // XP2 stores SeeHidden but always selects the first hidden layer here.
    sight.SetSeeHiddenType(unit, 0);
    return true;
}

// Linux XP2 RVA 0x235b2c0
bool AdjustUnitSeeHidden::Remove(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.SetSeeHiddenType(unit, -1);
    return true;
}

// Linux XP2 RVA 0x235b300
bool AdjustUnitSeeThroughFeatures::Initialize(bool can_see) {
    enabled = can_see;
    return true;
}

// Linux XP2 RVA 0x235b370
bool AdjustUnitSeeThroughFeatures::Apply(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.SetCanSeeThroughFeatures(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x235b390
bool AdjustUnitSeeThroughFeatures::Remove(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.SetCanSeeThroughFeatures(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x235b3d0
bool AdjustUnitSeeThroughTerrain::Initialize(bool can_see) {
    enabled = can_see;
    return true;
}

// Linux XP2 RVA 0x235b440
bool AdjustUnitSeeThroughTerrain::Apply(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.SetCanSeeThroughTerrain(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x235b460
bool AdjustUnitSeeThroughTerrain::Remove(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.SetCanSeeThroughTerrain(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x235b4a0
bool AdjustUnitSight::Initialize(int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b520
bool AdjustUnitSight::Apply(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.ChangeSightRange(unit, amount);
    return true;
}

// Linux XP2 RVA 0x235b540
bool AdjustUnitSight::Remove(GameCore::Unit::Sight::Manager& sight, GameCore::Unit::Instance& unit) const {
    sight.ChangeSightRange(unit, Simulation::Movement::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2419a70
void AddMountainPortal::AddAt(Simulation::PlotCoord source, const GameCore::Map::IInstance::Plot& plot) const {
    const auto& tile = tiles.plots.at(plot.index);
    if (!Simulation::Stats::IsMountain(tile) && !tile.IsWater(tiles.defs))
        routes.AddPortalAtPlot(plot.GetLocation(), source);
}

// Linux XP2 RVA 0x2419bc0
void AddMountainPortal::RemoveAt(Simulation::PlotCoord source, const GameCore::Map::IInstance::Plot& plot) const {
    if (!Simulation::Stats::IsMountain(tiles.plots.at(plot.index)))
        routes.RemovePortalAtPlot(plot.GetLocation(), source);
}

// Linux XP2 RVA 0x23cc9b0
bool AddMountainPortal::Apply(std::optional<Simulation::PlotCoord> source) const {
    if (source) tiles.map.IterateNeighbors(*source, 1, [&](const GameCore::Map::IInstance::Plot* p) { AddAt(*source, *p); });
    return false;
}

// Linux XP2 RVA 0x23ccac0
bool AddMountainPortal::Remove(std::optional<Simulation::PlotCoord> source) const {
    if (source) tiles.map.IterateNeighbors(*source, 1, [&](const GameCore::Map::IInstance::Plot* p) { RemoveAt(*source, *p); });
    return false;
}

} // namespace GameEffects::Effects

namespace Simulation::Movement {

namespace {
// Each grant can run gameplay listeners. Read the next tile after the previous
// callback and preserve repeated neighbors on narrow, wrapping maps.
template<class Matches>
void grant_at_unit(UnitYield world, const GameCore::Unit::Instance& unit, int32_t yield, int32_t amount, Matches matches) {
    if (unit.GetOwner() == -1) return;
    const auto& tiles = world.tiles;
    const auto* center = unit.GetPlot(tiles.map);
    if (!center) throw std::logic_error("yield grant requires a placed unit");
    const auto owner = unit.GetOwner();
    const auto grant = [&](const GameCore::Map::IInstance::Plot& plot) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236dda0
bool GrantUnitFeatureYield::Initialize(int32_t feature_type, int32_t yield_type, int32_t amount_q8) {
    feature = feature_type;
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236de90
bool GrantUnitFeatureYield::Apply(Simulation::Movement::UnitYield world, const GameCore::Unit::Instance& unit) const {
    Simulation::Movement::grant_at_unit(world, unit, yield, amount, [&](const Simulation::PlotYield::Plot& tile) {
        return Simulation::TeleportOperations::GetFeatureType(tile) == feature;
    });
    return false;
}

// Linux XP2 RVA 0x236df90
bool GrantUnitFeatureYield::Remove(const GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x236e5b0
bool GrantUnitTerrainYield::Initialize(int32_t terrain_type, int32_t yield_type, int32_t amount_q8) {
    terrain = terrain_type;
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236e6a0
bool GrantUnitTerrainYield::Apply(Simulation::Movement::UnitYield world, const GameCore::Unit::Instance& unit) const {
    Simulation::Movement::grant_at_unit(world, unit, yield, amount, [&](const Simulation::PlotYield::Plot& tile) {
        return tile.GetTerrainType() == terrain;
    });
    return false;
}

// Linux XP2 RVA 0x236e7a0
bool GrantUnitTerrainYield::Remove(const GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x236e3b0
bool GrantUnitNaturalWonderYield::Initialize(int32_t yield_type, int32_t amount_q8) {
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236e470
bool GrantUnitNaturalWonderYield::Apply(Simulation::Movement::UnitYield world, const GameCore::Unit::Instance& unit) const {
    Simulation::Movement::grant_at_unit(world, unit, yield, amount, [&](const Simulation::PlotYield::Plot& tile) {
        return tile.IsNaturalWonder(world.tiles.defs);
    });
    return false;
}

// Linux XP2 RVA 0x236e570
bool GrantUnitNaturalWonderYield::Remove(const GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x236e580
bool GrantUnitNaturalWonderYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23cc990
const char* AddMountainPortal::GetTypeName() { return "EFFECT_MOUNTAIN_PORTAL"; }

// Linux XP2 RVA 0x23cc9a0
void AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e1e40
void AddMountainPortal::Construct() {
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
    ::xp2::unimplemented(0x25e1e40);
}

// Linux XP2 RVA 0x234b4e0
const char* AdjustEmbarkedUnitMovement::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMBARKED_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x234b4f0
void AdjustEmbarkedUnitMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2487470
void AdjustEmbarkedUnitMovement::Construct() {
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
    ::xp2::unimplemented(0x2487470);
}

// Linux XP2 RVA 0x2355330
const char* AdjustUnitAttackAndMove::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_AND_MOVE"; }

// Linux XP2 RVA 0x2355340
void AdjustUnitAttackAndMove::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b0680
void AdjustUnitAttackAndMove::Construct() {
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
    ::xp2::unimplemented(0x24b0680);
}

// Linux XP2 RVA 0x23573d0
const char* AdjustUnitExertZoc::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXERT_ZOC"; }

// Linux XP2 RVA 0x23573e0
void AdjustUnitExertZoc::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b7cf0
void AdjustUnitExertZoc::Construct() {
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
    ::xp2::unimplemented(0x24b7cf0);
}

// Linux XP2 RVA 0x2358680
const char* AdjustUnitHiddenVisibility::GetTypeName() { return "EFFECT_ADJUST_UNIT_HIDDEN_VISIBILITY"; }

// Linux XP2 RVA 0x2358690
void AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bd2f0
void AdjustUnitHiddenVisibility::Construct() {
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
    ::xp2::unimplemented(0x24bd2f0);
}

// Linux XP2 RVA 0x2358c00
const char* AdjustUnitIgnoreTerrainCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST"; }

// Linux XP2 RVA 0x2358c10
void AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bf330
void AdjustUnitIgnoreTerrainCost::Construct() {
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
    ::xp2::unimplemented(0x24bf330);
}

// Linux XP2 RVA 0x2359240
const char* AdjustUnitIgnoreZoc::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_ZOC"; }

// Linux XP2 RVA 0x2359250
void AdjustUnitIgnoreZoc::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bf8a0
void AdjustUnitIgnoreZoc::Construct() {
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
    ::xp2::unimplemented(0x24bf8a0);
}

// Linux XP2 RVA 0x23598d0
const char* AdjustUnitMoveAndAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK"; }

// Linux XP2 RVA 0x23598e0
void AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c1e40
void AdjustUnitMoveAndAttack::Construct() {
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
    ::xp2::unimplemented(0x24c1e40);
}

// Linux XP2 RVA 0x235b100
const char* AdjustUnitSeaMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEA_MOVEMENT"; }

// Linux XP2 RVA 0x235b110
void AdjustUnitSeaMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c7ad0
void AdjustUnitSeaMovement::Construct() {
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
    ::xp2::unimplemented(0x24c7ad0);
}

// Linux XP2 RVA 0x235b220
const char* AdjustUnitSeeHidden::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_HIDDEN"; }

// Linux XP2 RVA 0x235b230
void AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c8030
void AdjustUnitSeeHidden::Construct() {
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
    ::xp2::unimplemented(0x24c8030);
}

// Linux XP2 RVA 0x235b2e0
const char* AdjustUnitSeeThroughFeatures::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES"; }

// Linux XP2 RVA 0x235b2f0
void AdjustUnitSeeThroughFeatures::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c8590
void AdjustUnitSeeThroughFeatures::Construct() {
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
    ::xp2::unimplemented(0x24c8590);
}

// Linux XP2 RVA 0x235b3b0
const char* AdjustUnitSeeThroughTerrain::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_THROUGH_TERRAIN"; }

// Linux XP2 RVA 0x235b3c0
void AdjustUnitSeeThroughTerrain::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c8af0
void AdjustUnitSeeThroughTerrain::Construct() {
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
    ::xp2::unimplemented(0x24c8af0);
}

// Linux XP2 RVA 0x235b480
const char* AdjustUnitSight::GetTypeName() { return "EFFECT_ADJUST_UNIT_SIGHT"; }

// Linux XP2 RVA 0x235b490
void AdjustUnitSight::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c9050
void AdjustUnitSight::Construct() {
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
    ::xp2::unimplemented(0x24c9050);
}

// Linux XP2 RVA 0x235bd10
const char* AdjustUnitTradeRoutePlunderImmunity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY"; }

// Linux XP2 RVA 0x235bd20
void AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cab60
void AdjustUnitTradeRoutePlunderImmunity::Construct() {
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
    ::xp2::unimplemented(0x24cab60);
}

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

// XP2 pending 0x2596e50
void AdjustUnitValidTerrain::Construct() {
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
    ::xp2::unimplemented(0x2596e50);
}

// Linux XP2 RVA 0x236dd80
const char* GrantUnitFeatureYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_FEATURES"; }

// Linux XP2 RVA 0x236dd90
void GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f0510
void GrantUnitFeatureYield::Construct() {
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
    ::xp2::unimplemented(0x24f0510);
}

// Linux XP2 RVA 0x236e390
const char* GrantUnitNaturalWonderYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_NATURAL_WONDERS"; }

// Linux XP2 RVA 0x236e3a0
void GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f0fd0
void GrantUnitNaturalWonderYield::Construct() {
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
    ::xp2::unimplemented(0x24f0fd0);
}

// Linux XP2 RVA 0x236e590
const char* GrantUnitTerrainYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_TERRAINS"; }

// Linux XP2 RVA 0x236e5a0
void GrantUnitTerrainYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f1530
void GrantUnitTerrainYield::Construct() {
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
    ::xp2::unimplemented(0x24f1530);
}

} // namespace GameEffects::Effects
