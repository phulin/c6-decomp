#include "UnitOwnerFixture.hpp"

namespace {
using namespace owner_tests;

void transfer() {
    Fixture f;
    auto* old = f.grants.InitUnit(barbarians, warrior, center);
    old->military_formation = 1;
    old->build_charges = 1;
    old->health.damage = 25;
    old->promotions = {3, 1, 6};
    f.moving(*old).SetOriginalOwner(1);
    f.moving(*old).embarked = true;
    f.xp(*old).can_promote = true;
    f.xp(*old).level = 2;
    f.xp(*old).points = 4;
    Unit* result = old;
    f.transfer.ChangeOwner(nullptr, 0, false, true, &result);
    check(result == old && f.trace.empty(), "null source leaves output untouched");
    f.transfer.initialize = [&](Id owner, PlotCoord location, Hash hash, bool levy) {
        check(old->operations.IsDelayedDeath() && !old->operations.location.IsValid() &&
              !location.IsValid() && owner == 0 && hash == 0x10002 && levy, "kill before allocation");
        old->promotions.clear();
        auto* next = f.grants.InitUnit(owner, location, hash);
        f.xp(*next).promoted = [&](Id id) { f.trace += std::to_string(id) + " "; };
        f.trace += "create ";
        return next;
    };
    f.transfer.levy_changed = [&](Unit& u) {
        check(u.levied && u.operations.location == center && f.moving(u).GetOriginalOwner() == 1,
              "original owner before placement and levy");
        f.trace += "levy ";
    };
    f.live.formation_signal = [&](const Unit&) { f.trace += "formation "; };
    f.transfer.processed = [&](Unit& u) {
        check(u.processed_turn && !f.moving(u).CanMove(), "finish moves before processing");
        f.trace += "processed ";
    };
    f.transfer.unit_signal = [&](Unit&) {
        check(result == old, "destination published after signal");
        f.trace += "signal ";
    };
    f.transfer.ChangeOwner(old, 0, true, true, &result);
    check(result && result != old && result->owner == 0 && result->id == old->id &&
          result->type == warrior && !f.moving(*result).embarked && result->build_charges == 1 &&
          result->health.damage == 25 && result->military_formation == 1 &&
          result->promotions == std::set<Id>{1, 3}, "transfer saved fields");
    check(f.xp(*result).level == 2 && f.xp(*result).points == 4 && f.xp(*result).can_promote &&
          f.xp(*result).at_threshold, "destination experience and readiness");
    check(f.trace == "death sight create levy event damage formation 1 3 processed signal " &&
          f.events == std::vector<ops::Event>{{ops::EventType(0xb2176dc4), 0, 1, 3}}, "transfer order");
    check(f.grants.occupants.IsUnitAt({GameCore::PlayerTypes(0), result->id, GameCore::Player::ComponentID::UNIT}, center.x, center.y, 0) &&
          !f.grants.occupants.IsUnitAt({GameCore::PlayerTypes(barbarians), old->id, GameCore::Player::ComponentID::UNIT}, center.x, center.y, 0) &&
          f.grants.layer_zero_counts.at(f.map.GetPlotIndex(center)) == 1, "live map replacement");
    f.unchanged_rng();
}

void failures() {
    Fixture f;
    auto* old = f.grants.InitUnit(barbarians, warrior, center);
    Unit* result = old;
    f.transfer.initialize = [](Id, PlotCoord, Hash, bool) -> Unit* { return nullptr; };
    f.transfer.ChangeOwner(old, 0, false, false, &result);
    check(!result && old->operations.IsDelayedDeath(), "failed allocation retains delayed death");
    f.transfer.initialize = {};
    f.grants.plot = [](const auto& unit, const auto& plot) {
        return init::PlacementPlot{.impassable = unit.owner == 0 && plot.location == center, .revealed = true};
    };
    old = f.grants.InitUnit(barbarians, warrior, center);
    f.transfer.ChangeOwner(old, 0, false, false, &result);
    check(old->operations.IsDelayedDeath() && result && result->operations.IsDelayedDeath() &&
          !result->processed_turn && !result->operations.location.IsValid(), "placement failed, both dying");
    old = f.grants.InitUnit(barbarians, warrior, center);
    old->build_charges = 0;
    f.transfer(old, 0, false, true, &result);
    check(result && result->processed_turn && !result->operations.IsDelayedDeath() &&
          result->operations.location != center && result->operations.location.IsValid() &&
          result->build_charges == 3 && f.events.empty(), "alternate plot and zero source charges");
    f.unchanged_rng();
}
} // namespace

int main() {
    transfer();
    failures();
}
