#include "GameCore/Unit/Instance.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace owner_tests;

void unit_identity() {
    auto* detached = new Unit{0, 0, 1};
    int disconnects = 0;
    std::weak_ptr<int> lifetime;
    {
        auto token = std::make_shared<int>(1);
        lifetime = token;
        detached->archaeology.unsubscribe_home = [token, &disconnects] { ++disconnects; };
    }
    check(!lifetime.expired() && !disconnects, "unit retains the home subscription");
    Unit::Delete(detached);
    check(lifetime.expired() && disconnects == 1, "deletion disconnects home before releasing storage");

    Fixture f;
    auto& grants = f.grants;
    grants.experience = [&](Unit& u) -> GameCore::Unit::Experience& { return f.xp(u); };
    auto& u = *grants.Create(1, warrior);
    check(u.IsKindOf(0) && u.IsFinalKindOf(0) && !u.IsKindOf(1) && !u.IsFinalKindOf(1) &&
          !u.IsKindOf(~0u) && !u.IsFinalKindOf(~0u), "unit type predicates accept only zero");
    const auto key = u.trade.key;
    {
        auto trade = u.trade;
        trade.Reset();
    }
    check(u.trade.key == key && key.id == u.id, "trade destruction leaves the owning unit intact");
    check(u.GetDefinition(grants) == &grants.types[warrior] && u.GetOwner() == 1 &&
          u.GetID() == 0x10000 && !u.HasProcessedTurn(), "new unit identity");
    const auto& properties = u.GetDynamicProperties();
    check(properties.empty(), "new unit properties");
    u.EditDynamicProperties()[0x87654321].Set(-3);
    check(properties.at(0x87654321).AsInt() == -3 && &properties == &u.EditDynamicProperties(),
          "unit property map shared by read and edit");
    u.processed_turn = true;
    check(u.HasProcessedTurn() && u.GetOwner() == 1, "live turn flag");

    auto& xp = u.EditExperience();
    const auto& view = u.GetExperience();
    xp.points = 8;
    check(&view == &f.xp(u) && view.GetExperiencePoints() == 8 && !view.CanPromote(), "experience storage");
    xp.can_promote = true;
    check(view.CanPromote() && !view.notify_needed, "promotion readiness is independent of notification state");
    xp.can_promote = false;
    const auto& queue = u.GetOperationQueue();
    u.operations.queue.emplace_back(5, 3, ops::awake, -1);
    check(&queue == &u.operations.queue && queue.size() == 1 && queue.front().runtime_id == 5,
          "operation queue remains live");
    check(&u.GetReligion() == &u.religion, "religion storage");

    Unit loaded{0, -1, 0xfedcba98};
    check(!loaded.GetDefinition(grants) && loaded.GetID() == 0xfedcba98, "absent definition and full ID");
    loaded.InitializeDefinition(grants, 0);
    check(loaded.GetType() == 0 && loaded.GetDefinition(grants) == grants.types.data(), "index");
    grants.types[1].hash = grants.types[0].hash = 0xf1324321;
    loaded.InitializeDefinition(grants, 0xf1324321);
    check(loaded.GetType() == 1 && loaded.GetDefinition(grants) == &grants.types[1], "duplicate hash");
    loaded.InitializeDefinition(grants, 99);
    check(loaded.GetType() == -1 && !loaded.GetDefinition(grants), "unknown key clears previous link");
    loaded.type = static_cast<Id>(0xf1324321u);
    grants.types[1].trader = true;
    loaded.trade.IncrementPlunderImmunity(2);
    loaded.InitializePostLoad(grants);
    check(loaded.GetType() == 1 && loaded.GetDefinition(grants) == &grants.types[1] &&
          loaded.GetTrade().type_hash == 0xf1324321 && loaded.GetTrade().trader &&
          loaded.GetTrade().IsImmuneToPlunder(2), "post-load resolves the trader without resetting it");
    f.unchanged_rng();
}

void coordinates() {
    Fixture f;
    auto& grants = f.grants;
    auto& occupants = grants.occupants;
    grants.types[warrior].layer = 3;
    auto& u = *grants.InitUnit(0, warrior, center);
    const auto& location = u.GetLocation();
    check(&location == &u.operations.location && location == center && u.GetX() == 0 && u.GetY() == 4 &&
          u.GetPlot(f.map) == f.map.GetPlot(center), "position and plot");
    const GameCore::LayeredPlotCoord literal{{-9, 6}, 0x80000001};
    check(literal.location == PlotCoord{-9, 6} && literal.layer == 0x80000001, "full layer width");

    u.layer = 9;
    check(u.GetLocationLayer(occupants) == 3, "look up actual map membership");
    const auto before = u.GetLayeredLocation(occupants);
    occupants.RemoveUnit({PlayerTypes(u.owner), u.id, ComponentID::UNIT}, center, 3);
    occupants.AddUnit({PlayerTypes(1), u.id, ComponentID::UNIT}, center, 5, f.map);
    check(u.GetLocationLayer(occupants) == -1 && u.GetLayeredLocation(occupants).layer == init::none,
          "other owner with same unit ID does not match");
    occupants.AddUnit({PlayerTypes(u.owner), u.id, ComponentID::UNIT}, center, 5, f.map);
    check(u.GetLocationLayer(occupants) == 5, "new membership");
    u.operations.SetLocation({-1, 2});
    check(location == PlotCoord{-1, 2} && u.GetX() == -1 && u.GetY() == 2 &&
          u.GetPlot(f.map) == f.map.GetPlot(11, 2), "raw coordinates and wrapped plot");
    u.operations.SetLocation({-9999, 2});
    const auto off_map = u.GetLayeredLocation(occupants);
    check(!u.GetPlot(f.map) && u.GetLocationLayer(occupants) == -1 &&
          off_map.location == PlotCoord{-9999, 2} && off_map.layer == init::none &&
          before.location == center && before.layer == 3, "invalid location and independent layered copy");
    f.unchanged_rng();
}

void flags_and_charges() {
    Fixture f;
    auto& def = f.grants.types[warrior];
    def.action_charges = 6;
    def.disaster_charges = 4;
    def.zoc = true;
    auto& u = *f.grants.Create(0, warrior);
    check(u.GetDisasterCharges() == 4 && u.GetActionCharges() == 6 && u.zoc, "initial values");
    u.SetActionCharges(-9);
    check(u.GetActionCharges() == -9 && u.GetDisasterCharges() == 4 && u.build_charges == 3,
          "action setter does not clamp or consume other charges");
    u.SetActionCharges(0);
    u.SetExertsZOC(false);
    u.SetDominantOnConquer(true);
    u.SetBarbarianTargetPlayer(63);
    check(!u.zoc && u.IsDominantOnConquer() && u.GetBarbarianTargetPlayer() == GameCore::PlayerTypes{63} && !u.GetActionCharges(),
          "independent writes");
    u.SetExertsZOC(true);
    u.SetDominantOnConquer(false);
    u.SetBarbarianTargetPlayer(-1);
    check(u.zoc && !u.IsDominantOnConquer() && u.GetBarbarianTargetPlayer() == GameCore::PlayerTypes{-1}, "clear conquest and target");

    auto& mover = f.moving(u);
    TurnUnit turn{mover, u.health, u.operations};
    RebaseMember member{turn, nullptr, 3, &u};
    u.ChangeAirSlotModifier(-5);
    check(member.GetAirSlots() == -2, "air capacity has no floor");
    u.ChangeAirSlotModifier(INT32_MIN);
    check(u.air_slot_modifier == INT32_MAX - 4, "air slot counter wraps");
    f.unchanged_rng();
}

void formation() {
    Fixture f;
    f.grants.feature_count = 2;
    auto& u = *f.grants.Create(0, warrior);
    auto& player = f.grants.State(0).movement;
    auto& mover = f.moving(u);
    const auto id = mover.formation.value();
    auto& group = player.formations.at(id);
    check(player.GetFormation(u.id) == &group && !group.IgnoresZOC(), "existing member link");
    mover.SetIgnoreZOC(true);
    check(mover.IgnoresZOC() && !group.IgnoresZOC(), "unit write precedes group refresh");
    player.UpdateAttributes(id, f);
    check(group.IgnoresZOC(), "formation aggregates the member flag");
    mover.SetIgnoreZOC(false);
    player.UpdateAttributes(id, f);
    check(!mover.IgnoresZOC() && !group.IgnoresZOC(), "clear member and refresh");
    const auto& mods = mover.GetMovementModifiers();
    mover.modifiers.ChangeExtraMoves(2);
    check(&mods == &mover.modifiers && mods.GetExtraMoves() == 2 && mover.GetMaxMoves() == 4,
          "movement modifiers are borrowed");

    mover.SetIgnoreTerrain(16, true);
    mover.SetIgnoreFeature(1, true);
    check(mover.GetInvalidTerrain(16) && mover.GetIgnoreTerrain(16) && mover.GetIgnoreFeature(1) &&
          !mover.GetIgnoreFeature(0), "independent vectors");
    mover.RemoveInvalidTerrain(-1);
    mover.RemoveInvalidTerrain(17);
    check(mover.GetInvalidTerrain(16), "sentinel and upper bound skip");
    mover.RemoveInvalidTerrain(16);
    check(!mover.GetInvalidTerrain(16) && group.GetIgnores(player.units, 16, 1) ==
          Simulation::Movement::Ignores{true, true, false, false}, "ignore masks survive terrain removal");
    mover.SetIgnoreFeature(1, false);
    mover.SetIgnoreTerrain(16, false);
    check(!mover.GetIgnoreTerrain(16) && !mover.GetIgnoreFeature(1), "clear ignore masks");
    mover.formation.reset();
    check(!player.GetFormation(u.id) && player.GetFormationMaxMoves(u.id) == -1, "detached member");
    mover.formation = id + 1;
    check(!player.GetFormation(u.id) && player.GetFormationMovesRemaining(u.id) == -256, "missing group");
    f.unchanged_rng();
}

void readiness() {
    Fixture f;
    auto& u = *f.grants.InitUnit(0, warrior, center);
    auto& move = f.moving(u);
    auto& group = f.grants.State(0).movement.formations.at(*move.formation);
    ops::FormationState formation{group, center, {}};
    ops::Context context{};
    context.unit_id = u.id;
    context.local_player = 1;
    GameCore::Unit::Operations::Manager actor{move, u.operations, nullptr, context, f, &formation};
    move.activity = ops::awake;
    move.SetNeedsAttention(true);
    check(UnitState::IsReadyToSelect(actor) && !actor.IsReadyToSelect() &&
          UnitState::IsReadyToAutomate(actor), "unit readiness is independent of local selection");
    u.operations.automation = 7;
    check(!UnitState::IsReadyToSelect(actor) && UnitState::IsReadyToAutomate(actor), "automated");
    u.operations.automation = -1;
    actor.formation = nullptr;
    check(!UnitState::IsReadyToSelect(actor), "cycle past detached member");
    actor.formation = &formation;
    u.operations.queue.emplace_back();
    check(!UnitState::IsReadyToSelect(actor) && !UnitState::IsReadyToAutomate(actor), "pending order");
    u.operations.queue.clear();
    move.remaining_q8 = 0;
    check(!UnitState::IsReadyToAutomate(actor) && !UnitState::IsReadyToSelect(actor), "no moves");
    f.unchanged_rng();
}
} // namespace

void unit_iinstance_tests();

int main() {
    try {
        unit_identity();
        coordinates();
        flags_and_charges();
        formation();
        readiness();
        unit_iinstance_tests();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c2cbc0 AttackRangeModifiers::toString

// XP2 test 0x2c29880 Instance::RestoreVisualState
