#include "c6/diplomacy_effects.hpp"

#include "c6/random.hpp"
#include "c6/relations.hpp"
#include "c6/war_declaration.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::diplomacy;
using c6::modifiers::Object;

void Check(bool result, const char* name) {
    if (!result) throw std::runtime_error(name);
}

struct Game {
    c6::Random gameplay;
    Manager sessions;
    PlayerDiplomacy p[2];
    DiplomaticRelations relations{2};
    c6::modifiers::ModifierSystem system;
    Object owner = std::make_shared<c6::modifiers::ModifierObject>(5);
    Object subject = std::make_shared<c6::modifiers::ModifierObject>(8);
    Object invalid = std::make_shared<c6::modifiers::ModifierObject>(9);
    c6::modifiers::SimpleModifierDefinition definition{};
    DiplomacyEffectContext game{relations, [this](const Object& o) {
        return o == owner ? p : o == subject ? p + 1 : nullptr;
    }, 10, false, false, &system};
    DiplomacyBlackboard& board = p[0].EditBlackboard();

    Game() {
        definition.id = "MAKE_PROMISE";
        for (Int i = 0; i < 2; ++i) {
            sessions.players[i].ai = !i;
            p[i].player = i;
            p[i].manager = &sessions;
            relations.players[i] = &p[i];
            p[i].EditBlackboard().Initialize(p[i], gameplay, false, true);
        }
        relations.SetHasMet(0, 1, 1);
    }
    Id Stamp(Id modifier) const {
        return p[0].GetBlackboard().GetUnsigned(modifier, 0x069a7776, 1);
    }
};

void Base() {
    Game f;
    DiplomacyBaseEffect effect;
    DiplomacyArguments args;
    Check(!effect.owner && !effect.GetGameEffects() && effect.update_while_dead && effect.reason_visibility == 1 &&
          !effect.override_value && !effect.GetMaxValue(), "constructor defaults");
    Check(!effect.Initialize(f.game, {}, f.definition, args) &&
          !effect.Initialize(f.game, f.invalid, f.definition, args) &&
          effect.GetGameEffects() == &f.system && !effect.owner, "owner interface required");
    args.initial_value = -1;
    args.max_value = -1024;
    args.increment_turns = 1023;
    args.reduction_value = -256;
    args.score_visibility = 512;
    args.update_while_dead = false;
    Check(effect.Initialize(f.game, f.owner, f.definition, args) &&
          &effect.GetOwner() == f.p && effect.initial_value == -1 && effect.GetMaxValue() == -4 &&
          effect.increment_value == -1 && effect.increment_turns == 3 && effect.reduction_value == 1 &&
          effect.score_visibility == 2 && effect.DiplomacyBaseEffect_Initialize(f.definition, args),
          "signed Q8 conversion and direction");
    effect.BeforeUpdate(7);
    Check(!effect.Apply(f.invalid, 7) && !effect.Remove(f.invalid, 7), "nonplayer subject");
    f.sessions.players[1].alive = false;
    Check(effect.Apply(f.subject, 7) && !effect.GetCurrentValue(1) && f.board.trackers[1].empty(),
          "dead skip succeeds");
    f.sessions.players[1].alive = true;
    Check(effect.Apply(f.subject, 7) && effect.GetCurrentValue(1) == -1, "alive subject dispatch");
    f.sessions.players[1].alive = false;
    Check(effect.Remove(f.subject, 7) && effect.GetCurrentValue(1) == -1, "dead removal skipped");
    effect.update_while_dead = true;
    Check(effect.Remove(f.subject, 7) && !effect.GetCurrentValue(1) &&
          effect.Apply(f.subject, 7) && effect.GetCurrentValue(1) == -1, "dead updates enabled");
    effect.AfterUpdate(19);
    Check(effect.modifier == 7 && effect.Remove(1, 7), "after update leaves captured id");
    effect.SetInitialValue(3);
    effect.SetMaxValue(6);
    effect.SetIncrementValue(2);
    effect.SetIncrementTurns(1);
    Check(effect.Apply(1, 7) && effect.GetCurrentValue(1) == 3 && effect.GetMaxValue() == 6,
          "typed application");
    f.board.Update();
    Check(effect.GetCurrentValue(1) == 5, "step and interval setters");
    effect.AccumulateExtraValue(-9, 1);
    Check(effect.override_value == -4 && effect.increment_value == -2 && effect.reduction_value == 1,
          "accumulation flips step");
    effect.SetModifierValue(-2);
    Check(effect.Apply(1, 7) && effect.GetCurrentValue(1) == -2 && !effect.override_value,
          "override replaces both start and cap then clears");
    effect.SetModifierValue(-2);
    Check(effect.Apply(1, 7) && !effect.override_value, "equal value consumes override");
    effect.AccumulateExtraValue(6, 1);
    Check(effect.override_value == 4 && effect.increment_value == 2 && effect.reduction_value == -1,
          "positive value reverses both directions");
    effect.Remove(1, 7);
    effect.reduction_turns = 2;
    effect.accumulates = true;
    effect.Apply(1, 7);
    Check(!f.board.trackers[1][7].IsActive() && effect.GetCurrentValue(1) == 4, "remove after override");
    effect.Apply(1, 7);
    Check(effect.GetCurrentValue(1) == 11, "initial plus twice the prior value");
    effect.BeforeUpdate(9);
    effect.SetModifierValue(2);
    effect.Apply(1, 12);
    Check(!effect.GetCurrentValue(1) && f.board.GetDiplomaticModifierFrom(1, -1, 12) == 512,
          "read id from hook and write id from apply");
    Check(!f.gameplay.calls, "no effect RNG");
}

void Metadata() {
    Game f;
    DiplomacyBaseEffect effect;
    effect.Initialize(f.game, f.owner, f.definition, {});
    f.board.Activate(1, 15, -257, -512, -1, 1, 1, 1, "negative", 1);
    Int n = 19;
    std::string text = "old";
    Check(!effect.GetMetaDataValue("DiplomaticValue", {}, 15, n) &&
          !effect.GetMetaDataValue("DiplomaticValue", f.invalid, 15, n) &&
          !effect.GetMetaDataValue("diplomaticvalue", f.subject, 15, n) && n == 19 &&
          !effect.GetMetaDataValue("DiplomaticValue", f.subject, 15, text) && text == "old",
          "metadata rejects missing interface, wrong key and text");
    Check(effect.GetMetaDataValue("DiplomaticValue", f.subject, 15, n) && !n, "score visibility");
    effect.score_visibility = 1;
    Check(effect.GetMetaDataValue("DiplomaticValue", f.subject, 15, n) && n == -512,
          "round through signed whole points");
}

void Simple() {
    Game f;
    DiplomacySimpleEffect effect;
    DiplomacyArguments args;
    Check(!effect.SupportsRemove() && effect.GetMessageThrottleTurns() == 20 &&
          effect.DiplomacySimpleEffect_Initialize(args), "simple defaults");
    args.statement_key = "enabled";
    args.hidden_agenda = true;
    args.description = "test";
    args.message_throttle = 3 * 256 + 128;
    args.message_threshold = 2 * 256;
    args.initial_value = 2 * 256;
    Check(effect.Initialize(f.game, f.owner, f.definition, args) &&
          effect.DiplomacyBaseEffect_Initialize(f.definition, args) &&
          effect.reason == 0x7a5c1020 && effect.threshold == 2 && effect.GetMessageThrottleTurns() == 3 &&
          effect.GetMaxValue() == 2, "simple arguments and default cap");
    effect.AttachModifier(3);
    effect.DetachModifier(4);
    Check(!effect.modifier, "attach and detach inert");
    effect.BeforeUpdate(7);
    Check(effect.Apply(1, 7) && !effect.CanSendStatement(1, 7) && f.board.numbers.empty(),
          "equality below threshold");
    effect.SetModifierValue(3);
    Check(effect.Apply(1, 7) && f.Stamp(7) == 10 && f.sessions.open.size() == 1, "kudo and stamp");
    const auto& kudo = f.sessions.open.front().pending.front();
    Check(kudo.type == 0x601660d6 && kudo.reason == 0x7a5c1020 && kudo.ai_state == 3 &&
          f.board.trackers[1][7].GetName() == "test", "hidden message uses modifier id hash");
    f.game.turn = 13;
    Check(!effect.CanSendStatement(1, 7), "inclusive throttle");
    f.game.turn = 14;
    Check(effect.CanSendStatement(1, 7), "after throttle");
    effect.SetModifierValue(3);
    effect.Apply(1, 7);
    Check(f.Stamp(7) == 10, "unchanged value leaves stamp");
    effect.threshold = -1;
    Check(!effect.CanSendStatement(1, 7), "positive value and negative threshold");
    effect.SetModifierValue(-2);
    effect.Apply(1, 7);
    Check(f.p[0].messages == std::vector<Message>{{false, 1, 0x7a5c1020, true}} &&
          f.Stamp(7) == 14, "warning rejected into retry queue before stamp");
    f.game.turn = 18;
    effect.SetModifierValue(-4);
    f.game.generating = true;
    effect.Apply(1, 7);
    f.game.generating = false;
    f.game.unserializing = true;
    effect.SetModifierValue(-5);
    effect.Apply(1, 7);
    Check(f.Stamp(7) == 14 && effect.GetCurrentValue(1) == -5 && f.p[0].messages.size() == 1,
          "generation and loading only suppress delivery");
    f.game.unserializing = false;
    effect.SetModifierValue(-3);
    effect.Apply(1, 7);
    Check(f.Stamp(7) == 18 && f.p[0].messages.size() == 1, "improvement below zero stamps silently");
    f.game.turn = 25;
    f.sessions.players[0].alive = false;
    Check(!effect.CanSendStatement(1, 7), "dead owner");
    f.sessions.players[0].alive = true;
    f.sessions.players[0].ai = false;
    Check(!effect.CanSendStatement(1, 7), "human owner");
    f.sessions.players[0].ai = true;
    f.p[0].met[1] = false;
    Check(!effect.CanSendStatement(1, 7) && effect.Remove(1, 7) && !effect.GetCurrentValue(1), "unmet and removal");
}

void WarningAndBinding() {
    Game f;
    DiplomacySimpleEffect effect;
    DiplomacyArguments args;
    args.diplomacy_key = "WARNING_STOP_SPYING_ON_ME";
    args.initial_value = -256;
    f.p[0].promise_costs = {{0xc298a89c, 5}};
    effect.Initialize(f.game, f.owner, f.definition, args);
    auto def = std::make_shared<c6::modifiers::SimpleModifierDefinition>(f.definition);
    c6::modifiers::DynamicModifier modifier(f.subject, def, effect.Bind());
    modifier.SetInstanceId(89);
    modifier.Activate();
    Check(f.Stamp(89) == 10 && f.sessions.open.empty() && effect.GetCurrentValue(1) == -1,
          "insufficient favor stamps even without a request");
    modifier.Deactivate();
    Check(!effect.GetCurrentValue(1), "bound removal");
    f.p[0].favor = 5;
    f.game.turn = 31;
    modifier.Activate();
    Check(f.Stamp(89) == 31 && f.sessions.open.size() == 1 &&
          f.sessions.open.front().pending.front().type == 0x20592d83 &&
          f.sessions.open.front().pending.front().ai_state == -1, "direct warning by diplomacy key");
    f.game.turn = 60;
    effect.SetModifierValue(-2);
    effect.Apply(1, 89);
    Check(f.Stamp(89) == 60 && f.p[0].messages.empty(), "direct rejection skips retry");
    effect.diplomacy_key.clear();
    f.game.turn = 100;
    effect.SetModifierValue(-3);
    effect.Apply(1, 89);
    Check(f.Stamp(89) == 60, "no statement flags");
}

template<class Effect>
void Event(Int expected, Int custom, DiplomacyBlackboard::Slots<Int> DiplomacyBlackboard::*counts,
           bool broken) {
    Game f;
    auto& count = (f.board.*counts)[1];
    Effect effect;
    DiplomacyArguments args;
    args.per_transgression = -257;
    args.per_kept_promise = 768;
    args.per_kept_pledge = 1024 + 511;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(args) &&
          effect.amount == custom, "specific argument and floor");
    args = {};
    args.reduction_turns = 2 * 256;
    args.statement_key = "statement";
    Check(effect.Initialize(f.game, f.owner, f.definition, args) && effect.amount == expected,
          "default event value");
    effect.BeforeUpdate(41);
    count = -1;
    Check(effect.Apply(1, 41) && count == -1 && f.board.trackers[1].empty(),
          "negative counts left intact");
    count = 0;
    Check(effect.Apply(1, 41) && f.board.trackers[1].empty(), "zero event skipped");
    count = 2;
    (f.board.*counts)[0] = 1;
    bool delivered = false;
    f.p[0].sent = [&](Message message) {
        Check(!count && f.board.trackers[1][41].IsActive() && !f.Stamp(41) &&
              message.kudo == (expected > 0), "consume, activate, notify, stamp, deactivate");
        delivered = true;
    };
    Check(effect.Apply(f.subject, 41) && delivered && !count && (f.board.*counts)[0] == 1 &&
          effect.GetCurrentValue(1) == 2 * expected && !f.board.trackers[1][41].IsActive(),
          "per subject event transfer then removal");
    count = 1;
    Check(effect.Apply(1, 41) && effect.GetCurrentValue(1) == 3 * expected && !count, "accumulate residual");
    f.p[0].DoTurn(11);
    f.p[0].DoTurn(12);
    Check(effect.GetCurrentValue(1) == 3 * expected + (expected < 0 ? 1 : -1), "decay on upkeep");
    f.board.Activate(1, 41, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Remove(1, 41) && f.board.trackers[1][41].IsActive() == !broken,
          "only broken events forward explicit remove");
}

void Events() {
    Event<DiplomacyBrokenPromise>(-6, -2, &DiplomacyBlackboard::broken_promise_count, true);
    Event<DiplomacyKeptPromise>(4, 3, &DiplomacyBlackboard::kept_promises, false);
    Event<DiplomacyNoPromise>(-3, -2, &DiplomacyBlackboard::no_promises, false);
    Event<DiplomacyBrokenPledge>(-6, -2, &DiplomacyBlackboard::broken_pledge_count, true);
    Event<DiplomacyKeptPledge>(4, 5, &DiplomacyBlackboard::kept_pledges, false);
    Event<DiplomacyNoPledge>(-3, -2, &DiplomacyBlackboard::no_pledges, false);

    Game f;
    c6::deals::Context deals;
    WarContext war{deals};
    f.p[0].OnPromiseBroken(1, 0xc298a89c, 10, war);
    DiplomacyBrokenPromise broken;
    broken.Initialize(f.game, f.owner, f.definition, {});
    broken.BeforeUpdate(21);
    broken.Apply(1, 21);
    Check(!f.board.GetBrokenPromisesOn(1) && f.board.GetBrokenPromiseTurn(1) == 10 &&
          !broken.GetCurrentValue(1) && !f.gameplay.calls, "instant reduction keeps retribution stamp");

    f.p[0].OnPromiseKept(1, 0x9c55a0d8, war);
    DiplomacyKeptPledge kept;
    DiplomacyArguments args;
    args.per_kept_pledge = INT32_MIN;
    args.reduction_turns = 256;
    kept.Initialize(f.game, f.owner, f.definition, args);
    kept.BeforeUpdate(11);
    f.board.ChangeKeptPledgesOn(1, 511);
    kept.Apply(1, 11);
    Check(!f.board.GetKeptPledgesOn(1) && !f.board.trackers[1][11].IsActive() &&
          !kept.GetCurrentValue(1), "wrapped product still consumes event and removes");
}
} // namespace

int main() {
    try {
        Base();
        Metadata();
        Simple();
        WarningAndBinding();
        Events();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
