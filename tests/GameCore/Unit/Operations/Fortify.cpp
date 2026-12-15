#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Simulation/Movement/Unit.hpp"

#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

namespace ops = Simulation::SkipTurn;
using namespace Simulation::Fortify;

void Check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

struct Fixture : ops::Effects {
    Simulation::Movement::Unit unit;
    ops::Operations operations;
    ops::Context context{};
    Handler handler{unit, operations, context, *this};
    ProcessingData data;
    std::vector<ops::Event> events;
    bool interrupt = false;

    Fixture() {
        unit.formation = 0;
        unit.activity = ops::awake;
        unit.base_moves = 2;
        unit.remaining_q8 = 512;
        unit.domain = 2;
        unit.combat = 20;
        context.owner = 5;
        context.unit_id = UINT32_MAX - 1;
        context.unit_human = true;
        context.friendly_count = 1;
        context.plot_unit_limit = 1;
    }

    void Send(std::int32_t owner, Simulation::Movement::Id id, ops::Event event) override {
        Check(owner == 5 && id == UINT32_MAX - 1, "wrong reporting identity");
        events.push_back(event);
        if (event.type == ops::EventType::activity) {
            Check(data.done && unit.activity == sentry && operations.fortify_turns == 2,
                  "activity report observes the capped counter, completion and Sentry");
            if (interrupt) {
                throw std::logic_error("interrupted");
            }
        }
    }

    std::optional<bool> CanStartOperation(std::int32_t, std::int32_t, std::int32_t) override {
        throw std::runtime_error("unexpected script");
    }
    void ProcessPending() override { throw std::runtime_error("unexpected diplomacy"); }
    void UpdateEndTurnBlockingState(std::int32_t) override {
        throw std::runtime_error("unexpected blocking update");
    }
};

void Eligibility() {
    Fixture f;
    auto& unit = f.unit;
    unit.can_attack = true;
    unit.combat = -1;
    Check(!IsCombat(unit) && !IsEverFortifyable(unit) && !f.handler.CanStart(),
          "can_attack alone is insufficient");
    unit.bombard_combat = 1;
    Check(IsCombat(unit) && f.handler.CanStart(), "positive bombard strength");
    unit.bombard_combat = -1;
    unit.ranged_combat = 1;
    Check(IsCombat(unit) && f.handler.CanStart(), "positive ranged strength");
    unit.ranged_combat = 0;
    unit.combat = 1;
    unit.can_attack = false;
    Check(IsCombat(unit), "positive melee strength");
    for (int domain = -1; domain <= 5; ++domain) {
        unit.domain = domain;
        const bool eligible = domain == 2 || domain == 3;
        Check(NoDefensiveBonus(unit) == (domain == 0), "sea defense exclusion");
        Check(IsEverFortifyable(unit) == eligible && IsFortifyable(unit) == eligible &&
              f.handler.CanStart() == eligible, "land and immobile");
    }
    unit.domain = 2;
    unit.embarked = true;
    unit.fight_while_embarked = true;
    Check(IsFortifyable(unit) && !f.handler.CanStart(), "embarked gate belongs to handler");
    unit.embarked = false;
    for (auto activity : {ops::sleep, ops::hold, ops::intercept, heal, sentry}) {
        unit.activity = activity;
        Check(IsWaiting(unit) && !f.handler.CanStart(), "waiting activity");
    }
    for (auto activity : {ops::awake, ops::operation, UINT32_MAX}) {
        unit.activity = activity;
        Check(!IsWaiting(unit) && f.handler.CanStart(), "nonwaiting activity");
    }
}

void Placement() {
    Fixture f;
    f.unit.remaining_q8 = 0;
    Check(f.handler.CanStart(), "equal count passes even without movement");
    f.context.friendly_count = UINT32_MAX;
    Check(!f.handler.CanStart(), "unsigned over limit at zero turns");
    for (int turns : {-1, 1, 3}) {
        f.operations.fortify_turns = turns;
        Check(f.handler.CanStart(), "any nonzero counter bypasses stacking");
    }
    f.operations.fortify_turns = 0;
    f.context.unit_human = false;
    Check(f.handler.CanStart(), "nonhuman bypasses stacking");
    f.unit.formation.reset();
    Check(!f.handler.CanStart(), "formation required even for AI");
    Check(f.events.empty() && !f.unit.remaining_q8 && f.operations.fortify_turns == 0,
          "queries leave state unchanged");
}

void Counter() {
    Fixture f;
    auto& ops_state = f.operations;
    SetFortifyTurns(ops_state, INT32_MIN);
    Check(GetFortifyTurns(ops_state) == 0, "negative floor");
    SetFortifyTurns(ops_state, 7);
    Check(GetFortifyTurns(ops_state) == 7, "setter does not apply turn maximum");

    f.data = {9, 1, {4, 2}, true, true, true, true};
    auto expected = f.data;
    expected.done = false;
    f.unit.remaining_q8 = 511;
    Check(!f.handler.Update(f.data) && f.data == expected && ops_state.fortify_turns == 7,
          "one raw movement point spent prevents increment and clears done");
    f.unit.remaining_q8 = 513;
    f.unit.attacks_remaining = 0;
    Check(!f.handler.Update(f.data) && f.data == expected && ops_state.fortify_turns == 8,
          "above maximum, attack state irrelevant, update does not cap");
    SetFortifyTurns(ops_state, INT32_MAX);
    Check(!f.handler.Update(f.data) && ops_state.fortify_turns == 0, "wrapped increment floors");
    Check(f.unit.remaining_q8 == 513 && f.events.empty(), "no movement expenditure or report");
}

void Progress() {
    Fixture f;
    f.unit.activity = ops::operation;
    f.operations.queue.push_back({33, 12, ops::awake, -1});
    const auto queue = f.operations.queue;
    f.handler.Start();
    Check(f.events == std::vector<ops::Event>{{ops::EventType::started, 0xd3a6f7e8}} &&
          f.operations.fortify_turns == 0 && f.unit.activity == ops::operation,
          "start reports subtype without integer argument");
    Check(!f.handler.Update(f.data) && f.operations.fortify_turns == 1, "first increment");
    f.data.done = true;
    Check(f.handler.CheckComplete(f.data) && !f.data.done && f.data.segment_done &&
          f.unit.activity == ops::operation && f.events.size() == 1, "below maximum");
    f.data = {};
    Check(!f.handler.Update(f.data) && f.operations.fortify_turns == 2, "second increment");
    Check(!f.handler.CheckComplete(f.data) && f.data.done && !f.data.segment_done &&
          f.unit.activity == sentry, "completion sets done without setting segment_done");
    Check(f.events.size() == 2 &&
          f.events.back() == ops::Event{ops::EventType::activity, 0, -793848223},
          "signed Sentry payload");
    Check(f.operations.queue == queue && f.unit.remaining_q8 == 512 && !f.handler.CanStart(),
          "handler leaves queue and movement intact");
    f.data = {2, 3, {7, 4}, false, true, true, true};
    auto expected = f.data;
    expected.done = true;
    SetFortifyTurns(f.operations, 6);
    Check(!f.handler.CheckComplete(f.data, 4) && f.operations.fortify_turns == 4 &&
          f.data == expected && f.events.size() == 2, "cap, preserve flags, suppress equal activity");
    Check(!f.handler.CheckComplete(f.data, -1) && f.operations.fortify_turns == 0,
          "signed maximum passes through setter");
}

void InterruptedReport() {
    Fixture f;
    SetFortifyTurns(f.operations, 3);
    f.interrupt = true;
    try {
        (void)f.handler.CheckComplete(f.data);
        Check(false, "subscriber failure was swallowed");
    } catch (const std::logic_error&) {
        Check(f.operations.fortify_turns == 2 && f.unit.activity == sentry && f.data.done,
              "committed writes survive report failure");
    }
}

}  // namespace

int main() {
    try {
        Eligibility();
        Placement();
        Counter();
        Progress();
        InterruptedReport();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
