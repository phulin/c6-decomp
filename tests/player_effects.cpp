#include "c6/player_effects.hpp"
#include "c6/plot_yield.hpp"
#include "c6/starting_grants.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::player_effects;

void check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

void validity() {
    c6::initialization::Configuration config;
    Player p;
    p.id = 5;
    config.slots[5].civilization = 0x81234567;
    check(!p.IsValid(config) && static_cast<Hash>(p.GetCivilizationType(config)) == 0x81234567,
          "uninitialized player");
    p.initialized = true;
    check(p.IsValid(config) && !p.IsParticipant(), "civilization independent of alive state");
    config.slots[5].civilization = c6::initialization::none;
    check(!p.IsValid(config), "live configuration change");
    p.id = 64;
    config.fallback.civilization = 0;
    check(p.IsValid(config) && p.GetCivilizationType(config) == 0, "fallback configuration");
}

void avoidance() {
    Player p;
    AdjustPlayerRandomEventsAvoided avoid;
    check(avoid.Initialize({}) && avoid.Apply(p) && p.avoided_events.empty(), "sentinel rejected");
    check(avoid.Initialize({.random_event_type = 32}) && avoid.Apply(p) && avoid.Apply(p),
          "duplicate entries");
    p.SetAvoidedRandomEvents(-7);
    p.RemoveAvoidedRandomEvents(9);
    check(p.GetAvoidedRandomEvents(-7) && p.avoided_events.size() == 3 &&
          avoid.Remove(p) && p.avoided_events == std::vector<Id>{32,32},
          "pop tail on non-tail match");
    p.RemoveAvoidedRandomEvents(32);
    check(p.GetAvoidedRandomEvents(32) && avoid.Remove(p) && !p.GetAvoidedRandomEvents(32),
          "each removal pops one entry");
}

void terrain() {
    Player p;
    p.terrain_work_impassable.resize(2);
    c6::plot_yield::Player view;
    view.terrain_work_source = &p.terrain_work_impassable;
    AdjustPlayerTerrainWorkImpassableModifier plus, minus;
    check(plus.Initialize({.terrain_type = 1, .ignore = true}) &&
          minus.Initialize({.terrain_type = 1}) && minus.Apply(p) && p.terrain_work_impassable[1] == -1,
          "false reduces work permission");
    check(plus.Apply(p) && !view.GetTerrainWorkImpassable(1) &&
          minus.Remove(p) && view.GetTerrainWorkImpassable(1) &&
          plus.Remove(p) && !view.GetTerrainWorkImpassable(1), "live terrain counter");
    p.ChangeTerrainWorkImpassable(INT32_MAX, 0);
    p.ChangeTerrainWorkImpassable(1, 0);
    check(p.terrain_work_impassable[0] == INT32_MIN, "signed counter wraps");
}

void hazards() {
    Player p;
    p.random_event_no_unit_damage.resize(3);
    p.opposing_damage.resize(3);
    Id calls = 0;
    auto lookup = [&](Id key) {
        ++calls;
        return key == -42 ? 1 : key == 123 ? -2 : key;
    };
    p.ChangeRandomEventNoUnitDamage(1, -1, lookup);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(10, -1, lookup);
    check(!p.GetRandomEventNoUnitDamage(-1, lookup) &&
          !p.GetRandomEventModifiedDamageOpposingPlayer(-1, lookup) && calls == 0, "skip sentinel");
    for (Id key : {3, 123}) {
        p.ChangeRandomEventNoUnitDamage(5, key, lookup);
        p.ChangeRandomEventModifiedDamageOpposingPlayer(7, key, lookup);
        check(!p.GetRandomEventNoUnitDamage(key, lookup) &&
              !p.GetRandomEventModifiedDamageOpposingPlayer(key, lookup), "index out of bounds");
    }
    AdjustRandomEventNoUnitDamage protect, expose;
    check(protect.Initialize({.random_event_type = -42, .no_damage = true}) &&
          expose.Initialize({.random_event_type = 1}) && expose.Apply(p) &&
          protect.Apply(p, lookup) && !p.GetRandomEventNoUnitDamage(1) &&
          expose.Remove(p) && p.GetRandomEventNoUnitDamage(-42, lookup) &&
          protect.Remove(p, lookup) && !p.GetRandomEventNoUnitDamage(1), "signed immunity count");
    AdjustRandomEventModifiedDamageOpposingPlayer change;
    check(AsInt(-1) == -1 && AsInt(511) == 1 && change.Initialize({.random_event_type = -42,
          .amount_q8 = -257}) && change.Apply(p, lookup) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(1) == -2 && change.Remove(p, lookup) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(-42, lookup) == 0, "signed Q8 opposing bonus");
    p.ChangeRandomEventModifiedDamageOpposingPlayer(INT32_MIN, 2);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(-1, 2);
    check(p.GetRandomEventModifiedDamageOpposingPlayer(2) == INT32_MAX, "opposing counter wrap");
}

void carbon() {
    Player p;
    Id type = 0;
    for (const char* name : {"RESOURCE_USAGE_BUILDING", "RESOURCE_USAGE_PROJECT",
                             "RESOURCE_USAGE_ROUTE", "RESOURCE_USAGE_UNIT"}) {
        AdjustCO2GenerationReduction effect;
        check(NameToResourceUsageType(c6::initialization::MakeHash(name)) == type &&
              effect.Initialize({.amount_q8 = 777, .resource_usage_type = name}) &&
              effect.Apply(p) && p.co2_reductions[type] == 3 &&
              effect.Remove(p) && !p.co2_reductions[type], "usage lookup and round trip");
        ++type;
    }
    p.ChangeCO2GenerationReduction(4, 10);
    AdjustCO2GenerationReduction missing;
    check(NameToResourceUsageType(0) == -1 && missing.Initialize({.amount_q8 = 512}) &&
          missing.Apply(p) && p.co2_reductions == std::array<Id,4>{}, "invalid resource usage");
}
} // namespace

int main() try {
    validity();
    avoidance();
    terrain();
    hazards();
    carbon();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
