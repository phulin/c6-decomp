#include "GameEffects/Effects/Diplomacy.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAngevinEmpire.hpp"
#include "GameEffects/Effects/DiplomacyAgendaArchipelagicState.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAyyubidDynasty.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBlackQueen.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBullMoose.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBushido.hpp"
#include "GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEndToSuffering.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEnvironment.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.hpp"
#include "GameEffects/Effects/DiplomacyAgendaExploitative.hpp"
#include "GameEffects/Effects/DiplomacyAgendaFlatEarther.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHornChestLoins.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHorseLord.hpp"
#include "GameEffects/Effects/DiplomacyAgendaKaitiakitanga.hpp"
#include "GameEffects/Effects/DiplomacyAgendaKublaiPax.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLastVikingKing.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLawgiver.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLordMines.hpp"
#include "GameEffects/Effects/DiplomacyAgendaMagnificences.hpp"
#include "GameEffects/Effects/DiplomacyAgendaOpportunist.hpp"
#include "GameEffects/Effects/DiplomacyAgendaOptimusPrinceps.hpp"
#include "GameEffects/Effects/DiplomacyAgendaParanoid.hpp"
#include "GameEffects/Effects/DiplomacyAgendaPatronArts.hpp"
#include "GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.hpp"
#include "GameEffects/Effects/DiplomacyAgendaQueenNile.hpp"
#include "GameEffects/Effects/DiplomacyAgendaRavenBanner.hpp"
#include "GameEffects/Effects/DiplomacyAgendaShortLifeGlory.hpp"
#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
#include "GameEffects/Effects/DiplomacyAgendaTrieuDefender.hpp"
#include "GameEffects/Effects/DiplomacyAgendaTurtler.hpp"
#include "GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.hpp"
#include "GameEffects/Effects/DiplomacyAgendaZealot.hpp"

#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using namespace Simulation::Diplomacy;
using Simulation::Modifiers::Object;

void Check(bool result, const char* name) {
    if (!result) throw std::runtime_error(name);
}

struct Game {
    GameCore::Random gameplay;
    GameCore::Diplomacy::Manager sessions;
    GameCore::Player::Diplomacy p[4];
    GameCore::Game::DiplomaticRelations relations{4};
    GameEffects::ModifierSystem system;
    Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(5);
    Object subject = std::make_shared<GameEffects::Objects::ModifierObject>(8);
    Object invalid = std::make_shared<GameEffects::Objects::ModifierObject>(9);
    GameEffects::SimpleModifierDefinition definition{};
    DiplomacyEffectContext game{relations, [this](const Object& o) {
        return o == owner ? p : o == subject ? p + 1 : nullptr;
    }, 10, false, false, &system};
    GameCore::Player::DiplomacyBlackboard& board = p[0].EditBlackboard();

    Game() {
        definition.id = "MAKE_PROMISE";
        for (Int i = 0; i < 4; ++i) {
            p[i].alive_majors = {0, 1, 2, 3};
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

template<class Product>
void AgendaLifetime() {
    using namespace GameEffects::Effects;
    auto product = std::make_shared<Product>();
    std::weak_ptr<Product> observation = product;
    std::shared_ptr<DiplomacyBaseEffect> effect = product;
    Check(!effect->owner && !effect->context && !effect->override_value &&
          effect->update_while_dead && effect->reason_visibility == 1 &&
          product->GetMessageThrottleTurns() == 20 && !product->hidden_agenda &&
          product->diplomacy_key.empty() && product->statement_key.empty() && effect->Description().empty(),
          Product::GetTypeName());
    product->diplomacy_key.assign(90, 'd');
    product->statement_key.assign(80, 's');
    product->description.assign(70, 'a');
    product->SetMaxValue(-7);
    product.reset();
    Check(!observation.expired() && dynamic_cast<Product*>(effect.get()) &&
          !effect->SupportsRemove() && effect->Description() == std::string(70, 'a') && effect->GetMaxValue() == -7,
          Product::GetTypeName());
    effect.reset();
    Check(observation.expired(), Product::GetTypeName());
}

void Agendas() {
    using namespace GameEffects::Effects;
    AgendaLifetime<DiplomacyAgendaAmbiorixArmy>();
    AgendaLifetime<DiplomacyAgendaAngevinEmpire>();
    AgendaLifetime<DiplomacyAgendaArchipelagicState>();
    AgendaLifetime<DiplomacyAgendaAyyubidDynasty>();
    AgendaLifetime<DiplomacyAgendaBlackQueen>();
    AgendaLifetime<DiplomacyAgendaBullMoose>();
    AgendaLifetime<DiplomacyAgendaBushido>();
    AgendaLifetime<DiplomacyAgendaCanadianExpeditionary>();
    AgendaLifetime<DiplomacyAgendaEndToSuffering>();
    AgendaLifetime<DiplomacyAgendaEnvironment>();
    AgendaLifetime<DiplomacyAgendaEthiopianHighlands>();
    AgendaLifetime<DiplomacyAgendaExploitative>();
    AgendaLifetime<DiplomacyAgendaFlatEarther>();
    AgendaLifetime<DiplomacyAgendaHammurabiDistricts>();
    AgendaLifetime<DiplomacyAgendaHornChestLoins>();
    AgendaLifetime<DiplomacyAgendaHorseLord>();
    AgendaLifetime<DiplomacyAgendaKaitiakitanga>();
    AgendaLifetime<DiplomacyAgendaKublaiPax>();
    AgendaLifetime<DiplomacyAgendaLastVikingKing>();
    AgendaLifetime<DiplomacyAgendaLawgiver>();
    AgendaLifetime<DiplomacyAgendaLordMines>();
    AgendaLifetime<DiplomacyAgendaMagnificences>();
    AgendaLifetime<DiplomacyAgendaOpportunist>();
    AgendaLifetime<DiplomacyAgendaOptimusPrinceps>();
    AgendaLifetime<DiplomacyAgendaParanoid>();
    AgendaLifetime<DiplomacyAgendaPatronArts>();
    AgendaLifetime<DiplomacyAgendaPerpetuallyOnGuard>();
    AgendaLifetime<DiplomacyAgendaQueenNile>();
    AgendaLifetime<DiplomacyAgendaRavenBanner>();
    AgendaLifetime<DiplomacyAgendaShortLifeGlory>();
    AgendaLifetime<DiplomacyAgendaSimonBolivar>();
    AgendaLifetime<DiplomacyAgendaTrieuDefender>();
    AgendaLifetime<DiplomacyAgendaTurtler>();
    AgendaLifetime<DiplomacyAgendaWithShieldOrOnIt>();
    AgendaLifetime<DiplomacyAgendaZealot>();
}

void Base() {
    Game f;
    GameEffects::Effects::DiplomacySimpleEffect simple;
    GameEffects::Effects::DiplomacyBaseEffect& effect = simple;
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
          effect.score_visibility == 2 && effect.DiplomacyBaseEffect::DiplomacyBaseEffect_Initialize(f.definition, args),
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
    GameEffects::Effects::DiplomacySimpleEffect simple;
    GameEffects::Effects::DiplomacyBaseEffect& effect = simple;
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
    GameEffects::Effects::DiplomacySimpleEffect effect;
    DiplomacyArguments args;
    Check(!effect.SupportsRemove() && effect.GetMessageThrottleTurns() == 20 &&
          effect.DiplomacySimpleEffect_Initialize(args), "simple defaults");
    args.statement_key = "enabled";
    args.hidden_agenda = true;
    args.description = "Diplomatic modifier description";
    args.message_throttle = 3 * 256 + 128;
    args.message_threshold = 2 * 256;
    args.initial_value = 2 * 256;
    Check(effect.Initialize(f.game, f.owner, f.definition, args) &&
          effect.DiplomacyBaseEffect_Initialize(f.definition, args) &&
          effect.reason == 0x7a5c1020 && effect.threshold == 2 && effect.GetMessageThrottleTurns() == 3 &&
          effect.GetMaxValue() == 2, "simple arguments and default cap");
    args.description.clear();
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
          f.board.trackers[1][7].GetName() == "Diplomatic modifier description", "hidden message uses modifier id hash");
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
    GameEffects::Effects::DiplomacySimpleEffect effect;
    DiplomacyArguments args;
    args.diplomacy_key = "WARNING_STOP_SPYING_ON_ME";
    args.initial_value = -256;
    f.p[0].promise_costs = {{0xc298a89c, 5}};
    effect.Initialize(f.game, f.owner, f.definition, args);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>(f.definition);
    GameEffects::Modifiers::DynamicModifier modifier(f.subject, def, effect.Bind());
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
void Event(Int expected, Int custom, GameCore::Player::DiplomacyBlackboard::Slots<Int>
               GameCore::Player::DiplomacyBlackboard::*counts,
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
    Event<GameEffects::Effects::DiplomacyBrokenPromise>(-6, -2, &GameCore::Player::DiplomacyBlackboard::broken_promise_count, true);
    Event<GameEffects::Effects::DiplomacyKeptPromise>(4, 3, &GameCore::Player::DiplomacyBlackboard::kept_promises, false);
    Event<GameEffects::Effects::DiplomacyNoPromise>(-3, -2, &GameCore::Player::DiplomacyBlackboard::no_promises, false);
    Event<GameEffects::Effects::DiplomacyBrokenPledge>(-6, -2, &GameCore::Player::DiplomacyBlackboard::broken_pledge_count, true);
    Event<GameEffects::Effects::DiplomacyKeptPledge>(4, 5, &GameCore::Player::DiplomacyBlackboard::kept_pledges, false);
    Event<GameEffects::Effects::DiplomacyNoPledge>(-3, -2, &GameCore::Player::DiplomacyBlackboard::no_pledges, false);

    Game f;
    Simulation::Deals::Context deals;
    WarContext war{deals};
    f.p[0].OnPromiseBroken(1, 0xc298a89c, 10, war);
    GameEffects::Effects::DiplomacyBrokenPromise broken;
    broken.Initialize(f.game, f.owner, f.definition, {});
    broken.BeforeUpdate(21);
    broken.Apply(1, 21);
    Check(!f.board.GetBrokenPromisesOn(1) && f.board.GetBrokenPromiseTurn(1) == 10 &&
          !broken.GetCurrentValue(1) && !f.gameplay.calls, "instant reduction keeps retribution stamp");

    f.p[0].OnPromiseKept(1, 0x9c55a0d8, war);
    GameEffects::Effects::DiplomacyKeptPledge kept;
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

template<class Effect>
void StatementGate(Id type, bool skip_start) {
    Game f;
    Effect effect;
    DiplomacyArguments args;
    args.message_threshold = 100 * 256;
    args.statement_key = "issue";
    args.reduction_turns = 2 * 256;
    Check(effect.Initialize(f.game, f.owner, f.definition, args) && !effect.SupportsRemove(),
          "incursion initialization");
    effect.BeforeUpdate(7);
    f.p[0].AddIncursionData(1, type, 0);
    f.p[0].AddIncursionData(0, type, 2);
    f.p[0].AddIncursionData(1, type + 1, 2);
    Check(!effect.HasNewIncursions(1, 0) && !effect.CanSendStatement(1, 7), "type, player and turn filter");
    f.p[0].AddIncursionData(1, type, 5);
    Check(effect.HasNewIncursions(1, 4) && !effect.HasNewIncursions(1, 5), "exclusive incident turn");
    f.sessions.players[0].ai = false;
    Check(!effect.CanSendStatement(1, 7), "human sender");
    f.sessions.players[0].ai = true;
    f.p[0].met[1] = false;
    Check(!effect.CanSendStatement(1, 7), "unmet sender");
    f.p[0].met[1] = true;
    f.game.start_turn = f.game.turn;
    Check(effect.CanSendStatement(1, 7) == !skip_start, "only settlement blocks start turn");
    f.sessions.players[0].alive = false;
    f.game.turn = 11;
    Check(effect.CanSendStatement(1, 7), "no live sender or score gate");
    f.sessions.players[0].alive = true;
    Check(effect.Apply(f.subject, 7) && f.Stamp(7) == 11 && f.sessions.open.size() == 1,
          "virtual gate used by simple effect");
    f.game.turn = 32;
    Check(!effect.CanSendStatement(1, 7), "old incursions blocked after cooldown");
    f.p[0].AddIncursionData(1, type, 12);
    f.game.turn = 31;
    Check(!effect.CanSendStatement(1, 7), "inclusive incursion throttle");
    f.game.turn = 32;
    Check(effect.CanSendStatement(1, 7), "fresh incursion after throttle");
    f.board.Activate(1, 7, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Remove(1, 7) && f.board.trackers[1][7].IsActive(), "explicit removal ignored");
}

void Incursions() {
    StatementGate<GameEffects::Effects::DiplomacyArchaeology>(0x1347b09f, false);
    StatementGate<GameEffects::Effects::DiplomacyEspionage>(0xc298a89c, false);
    StatementGate<GameEffects::Effects::DiplomacySettledCities>(0xfadf5055, true);
    Game f;
    GameEffects::Effects::DiplomacyArchaeology digs;
    GameEffects::Effects::DiplomacyEspionage spies;
    GameEffects::Effects::DiplomacySettledCities cities;
    DiplomacyArguments args;
    Check(digs.DiplomacySimpleEffect_Initialize(args) && digs.amount == -5 &&
          spies.DiplomacySimpleEffect_Initialize(args) && spies.amount == -5 &&
          cities.DiplomacySimpleEffect_Initialize(args) && cities.penalty == 3 && cities.range == 8 &&
          !cities.include_capital, "incursion defaults");
    args.per_transgression = -257;
    args.initial_value = 256;
    args.reduction_turns = 512;
    args.include_capital = true;
    args.penalty = 4 * 256 + 1;
    args.range = -513;
    digs.Initialize(f.game, f.owner, f.definition, args);
    spies.Initialize(f.game, f.owner, f.definition, args);
    cities.Initialize(f.game, f.owner, f.definition, args);
    digs.BeforeUpdate(1);
    spies.BeforeUpdate(2);
    cities.BeforeUpdate(3);
    Check(cities.range == 3 && cities.include_capital && cities.penalty == 4 &&
          digs.amount == -2 && spies.amount == -2, "incursion argument conversion");
    Check(digs.Apply(1, 1) && digs.GetCurrentValue(1) == 1 &&
          spies.Apply(1, 2) && !f.board.trackers[1].contains(2) &&
          cities.Apply(1, 3) && !f.board.trackers[1].contains(3), "empty histories");
    for (Id type : {0x1347b09fu, 0xc298a89cu, 0xfadf5055u})
        for (Int turn : {1, 2}) f.p[0].AddIncursionData(1, type, turn);
    Check(digs.Apply(1, 1) && digs.GetCurrentValue(1) == -4 && f.board.trackers[1][1].IsActive() &&
          spies.Apply(1, 2) && spies.GetCurrentValue(1) == -2 && !f.board.trackers[1][2].IsActive() &&
          cities.Apply(1, 3) && cities.GetCurrentValue(1) == -8, "two incidents treated differently");
    Check(spies.Apply(1, 2) && spies.GetCurrentValue(1) == -4 &&
          f.p[0].GetIncursionsSince(1, 0xc298a89c, 0) == 2, "espionage repeats without consuming history");
    f.p[0].ClearIncursionData(1);
    Check(cities.Apply(1, 3) && !cities.GetCurrentValue(1), "settled cities forces zero");
}

void Force() {
    Game f;
    GameEffects::Effects::DiplomacyForceIncursion effect;
    Int stage = 0, low = 8 * 256, current = 0;
    f.game.first_threshold_q8 = [&](Int owner) {
        Check(owner == 0 && stage == 0, "first diplomatic threshold");
        stage = 1;
        return low;
    };
    f.game.second_threshold_q8 = [&](Int owner) {
        Check(owner == 0 && stage == 1, "second diplomatic threshold");
        stage = 2;
        return 13 * 256;
    };
    f.game.regional_strength = [&](Int owner, Int other) {
        Check(owner == 0 && other == 1 && stage == 2, "strength orientation and query order");
        stage = 0;
        return current;
    };
    Check(!effect.SupportsRemove() && effect.Initialize(f.game, f.owner, f.definition, {}), "force defaults");
    effect.BeforeUpdate(4);
    for (const auto& [strength, score] : std::map<Int, Int>{{3, 0}, {4, -1}, {7, -1}, {8, -2}, {12, -2},
                                                           {13, -3}, {25, -3}, {26, -4}}) {
        current = strength;
        Check(effect.Apply(1, 4) && effect.GetCurrentValue(1) == score, "force bands at thresholds");
    }
    low = 8 * 256 + 3;
    current = 4;
    Check(effect.Apply(1, 4) && !effect.GetCurrentValue(1), "fractional half threshold");
    Check(effect.Remove(1, 4) && !f.board.trackers[1][4].IsActive(), "force removal");
}

void Governments() {
    Game f;
    Simulation::Policies::Rules rules;
    rules.governments.resize(2);
    rules.governments[0].other_government_intolerance = -5;
    rules.governments[1].other_government_intolerance = -3;
    Check(rules.governments[1].GetOtherGovernmentIntolerance() == -3, "government intolerance");
    Simulation::Policies::PlayerPolicies a(rules), b(rules);
    GameCore::Game::Culture game;
    GameCore::Player::Culture first(game), second(game);
    f.game.government_rules = &rules;
    f.game.governments.emplace(0, DiplomacyGovernment{a, first});
    f.game.governments.emplace(1, DiplomacyGovernment{b, second});
    GameEffects::Effects::DiplomacyGovernments effect;
    Check(effect.Initialize(f.game, f.owner, f.definition, {}), "government initialization");
    effect.BeforeUpdate(4);
    a.current = 0;
    Check(effect.Apply(1, 4) && !effect.GetCurrentValue(1), "missing government");
    b.current = 0;
    first.other_government_intolerance_multiplier_q8 = 128;
    second.ChangeOtherGovernmentIntoleranceMultiplier(1);
    first.ChangeOtherGovernmentIntoleranceModifier(3);
    second.ChangeOtherGovernmentIntoleranceModifier(-1);
    Check(effect.Apply(1, 4) && effect.GetCurrentValue(1) == 6, "matching reverses sum and halves toward zero");
    b.current = 1;
    Check(effect.Apply(1, 4) && effect.GetCurrentValue(1) == -7, "different governments and both modifiers");
    rules.governments[1].slots.push_back({1, 1});
    Check(effect.Apply(1, 4) && effect.GetCurrentValue(1) == -9, "unequal slots suppress both modifiers");
    Check(effect.Remove(1, 4) && !effect.GetCurrentValue(1), "government removal");
}

void OneSided() {
    Game f;
    GameEffects::Effects::DiplomacyOneSidedTrades effect;
    DiplomacyArguments args;
    args.max_value = 5 * 256;
    args.reduction_turns = 512;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(args) &&
          effect.trade_per_point == 10, "one sided defaults");
    effect.Initialize(f.game, f.owner, f.definition, args);
    effect.BeforeUpdate(4);
    auto& other = f.p[1].EditBlackboard();
    f.board.ChangeOneSidedTradeValueTo(1, 20, 10);
    other.ChangeOneSidedTradeValueTo(0, -10, 10);
    Check(effect.Apply(1, 4) && f.board.trackers[1].empty(), "only positive subject to owner value");
    other.ChangeOneSidedTradeValueTo(0, 49, 10);
    Check(effect.Apply(1, 4) && effect.GetCurrentValue(1) == 3 && !f.board.trackers[1][4].IsActive() &&
          other.GetOneSidedTradeValueTo(0) == 39, "truncated quotient and balance retained");
    Check(effect.Apply(1, 4) && effect.GetCurrentValue(1) == 2, "remaining room replaces old value");
    args.trade_value_per_modifier_point = 1;
    effect.DiplomacySimpleEffect_Initialize(args);
    f.board.Activate(1, 4, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Apply(1, 4) && effect.Remove(1, 4) && f.board.trackers[1][4].IsActive(), "zero divisor skipped");
    args.trade_value_per_modifier_point = -1;
    effect.DiplomacySimpleEffect_Initialize(args);
    Check(effect.Apply(1, 4) && !effect.GetCurrentValue(1) && !f.board.trackers[1][4].IsActive(),
          "unsigned division by negative argument");
}

void ThirdParty() {
    Game f;
    using Effect = GameEffects::Effects::DiplomacyThirdPartyEffects;
    Effect effect;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize({}) &&
          effect.type == Effect::Type::none && effect.max_magnitude == 10 && effect.amount == 5 &&
          effect.turns == 30, "third party defaults");
    Check(effect.ConvertTPETNameToEnum("DenouncedFriend") == Effect::Type::none &&
          effect.ConvertTPETNameToEnum("denouncedEnemy") == Effect::Type::none, "exact XP2 spellings");
    const char* names[] = {
        "DeclaredSurpriseWarOnFriend", "DenoucedFriend", "DeclaredFriendshipWithFriend", "AlliedWithFriend",
        "DeclaredSurpriseWarOnEnemy", "DenouncedEnemy", "DeclaredFriendshipWithEnemy", "AlliedWithEnemy"
    };
    for (Int i = 0; i < 8; ++i)
        Check(Int(effect.ConvertTPETNameToEnum(names[i])) == i + 1, "third party enum");
    DiplomacyArguments args;
    args.turns_to_fade = 10 * 256 + 1;
    args.amount_per_incident = -4 * 256 - 1;
    args.max_effect_magnitude = 3 * 256 + 128;
    args.effect_type = names[0];
    Check(effect.Initialize(f.game, f.owner, f.definition, args) && effect.amount == -5 &&
          effect.max_magnitude == 3 && effect.turns == 10, "third party arguments");
    effect.BeforeUpdate(6);
    auto& g = f.relations;
    const auto war = [&](Int a, Int b, Int aggressor, Int type, Int turn) {
        const auto index = g.index(a, b);
        g.war_types[index] = type;
        g.pairs[index].aggressor = aggressor;
        g.pairs[index].war_turn = turn;
    };
    constexpr Int surprise = 0x4396d725;
    g.SetHasDeclaredFriendship(0, 2, true, 1);
    g.SetIsAllied(0, 3, 1, 2);
    war(1, 2, 2, surprise, 7);
    war(1, 3, 1, 17, 9);
    Check(!effect.CalculateDeclaredSurpriseWarOnFriend(0, 1), "only subject initiated surprise war");
    war(1, 2, 1, surprise, 7);
    war(1, 3, 1, surprise, 1);
    f.p[1].denounced_turn[2] = 13;
    f.p[1].denounced_turn[3] = 0;
    g.SetHasDeclaredFriendship(1, 2, true, 6);
    g.SetHasDeclaredFriendship(1, 3, true, 2);
    g.SetIsAllied(1, 2, 1, 5);
    g.SetIsAllied(1, 3, 2, 10);
    Check(effect.CalculateDeclaredSurpriseWarOnFriend(0, 1) == -5 &&
          effect.CalculateDenoucedFriend(0, 1) == -5 &&
          effect.CalculateDeclaredFriendshipWithFriend(0, 1) == -4 &&
          effect.CalculateAlliedWithFriend(0, 1) == -8, "per incident fade, negative floor, future and expired");
    Check(!effect.CalculateDeclaredSurpriseWarOnEnemy(0, 1) && !effect.CalculateDenouncedEnemy(0, 1) &&
          !effect.CalculateDeclaredFriendshipWithEnemy(0, 1) && !effect.CalculateAlliedWithEnemy(0, 1),
          "friends excluded by enemy filter");
    for (Int i = 0; i < 4; ++i) {
        effect.type = effect.ConvertTPETNameToEnum(names[i]);
        Check(effect.Apply(1, 6) && effect.GetCurrentValue(1) == -3, "negative cap and dispatch");
    }
    Check(effect.Remove(1, 6) && f.board.trackers[1][6].IsActive(), "ignored incident removal");
    g.SetHasDeclaredFriendship(0, 2, false, 9);
    g.SetIsAllied(0, 3, -1, 9);
    f.p[0].denounced_turn[2] = 5;
    war(0, 3, 3, 12, 2);
    effect.amount = 5;
    Check(!effect.CalculateDeclaredSurpriseWarOnFriend(0, 1) &&
          effect.CalculateDeclaredSurpriseWarOnEnemy(0, 1) == 5 &&
          effect.CalculateDenouncedEnemy(0, 1) == 5 &&
          effect.CalculateDeclaredFriendshipWithEnemy(0, 1) == 4 &&
          effect.CalculateAlliedWithEnemy(0, 1) == 8, "war or denouncement and positive ceiling");
    for (Int i = 4; i < 8; ++i) {
        effect.type = effect.ConvertTPETNameToEnum(names[i]);
        Check(effect.Apply(1, 6) && effect.GetCurrentValue(1) == 3, "positive cap and dispatch");
    }
    effect.type = Effect::Type::none;
    Check(effect.Apply(1, 6) && !effect.GetCurrentValue(1), "unrecognized effect zero");
    f.p[0].alive_majors = {0, 1, 2};
    Check(effect.CalculateAlliedWithEnemy(0, 1) == 3, "only living majors");
    effect.turns = 0;
    bool rejected = false;
    try { (void)effect.CalculateAlliedWithEnemy(0, 1); }
    catch (const std::domain_error&) { rejected = true; }
    Check(rejected, "invalid duration stops at fixed division");
}

void FirstImpressions() {
    Game f;
    GameEffects::Effects::DiplomacyRandomEffect effect;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize({}) &&
          effect.range == 3 && !effect.difficulty_offset, "random defaults");
    DiplomacyArguments args;
    args.random_range = 2 * 256 + 128;
    args.difficulty_offset = -257;
    args.initial_value = 256;
    args.reduction_turns = 512;
    Check(effect.Initialize(f.game, f.owner, f.definition, args), "random initialization");
    f.board.first_impressions[1] = 20;
    effect.BeforeUpdate(9);
    Check(effect.Apply(1, 9) && f.board.GetBool(9, 0xe59a8aec, 1) && effect.GetCurrentValue(1) == -4 &&
          !f.board.trackers[1][9].IsActive(), "Q8 percentage before multiplication, human difficulty offset");
    f.board.first_impressions[1] = 99;
    Check(effect.Apply(1, 9) && effect.GetCurrentValue(1) == 1 && !f.board.trackers[1][9].IsActive(),
          "repeated application passes through to initial value and deactivation");
    f.sessions.players[1].ai = true;
    effect.BeforeUpdate(10);
    Check(effect.Apply(1, 10) && effect.GetCurrentValue(1) == 2 && f.board.GetBool(10, 0xe59a8aec, 1),
          "fresh modifier, nonhuman, top interval");
    f.board.Activate(1, 10, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Remove(1, 10) && f.board.trackers[1][10].IsActive() && !f.gameplay.calls,
          "random removal inert, effect never rerolls");
    f.board.Initialize(f.p[0], f.gameplay, false, false);
    const auto calls = f.gameplay.calls;
    effect.BeforeUpdate(11);
    Check(calls == 64 && effect.Apply(1, 11) && f.gameplay.calls == calls, "initialized board supplies roll");
}

void TradeRelations() {
    Game f;
    GameCore::Map::IInstance map{44, 26, true, false};
    GameCore::Trade::Manager game(map);
    f.relations.trade = &game;
    const Simulation::Trade::CityID a{0, 1}, b{1, 2}, c{1, 3}, d{2, 4};
    for (auto city : {a, b, c, d}) game.cities.push_back({city});
    auto& units = game.players[1].units;
    auto& trader = units.emplace_back();
    trader.key = {1, 1};
    trader.SetActiveRoute(b, a, {});
    GameEffects::Effects::DiplomacyTradeRelations effect;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize({}) &&
          effect.bonus == 2 && !effect.penalty && !effect.per_route && !effect.only_inbound, "trade defaults");
    DiplomacyArguments args;
    args.trade_bonus = 3 * 256 + 5;
    args.no_trade_penalty = 5 * 256 + 1;
    Check(effect.Initialize(f.game, f.owner, f.definition, args), "trade initialization");
    effect.BeforeUpdate(11);
    Check(trader.GetLastDestinationTradeCity() == a && !effect.HasTraderWaitingToRenew(1, 0) &&
          effect.Apply(1, 11) && effect.GetCurrentValue(1) == -5, "nonmatching unit type, no trade");
    trader.type_hash = 0xe2be9ece;
    Check(effect.HasTraderWaitingToRenew(1, 0) && !effect.HasTraderWaitingToRenew(1, 2) &&
          effect.Apply(1, 11) && !effect.GetCurrentValue(1), "idle trader with matching last destination");
    const auto add = [&](auto from, auto to, Id unit) {
        GameCore::Trade::Route route;
        route.Initialize(1, 1, {from.owner, unit}, from, to, 1);
        game.graph.AddPath(from, to, {1, 2});
        game.graph.AddRoute(from, to, route);
    };
    add(b, a, 1);
    add(c, a, 2);
    add(a, b, 3);
    Check(!effect.HasTraderWaitingToRenew(1, 0) && effect.Apply(1, 11) && effect.GetCurrentValue(1) == 3,
          "active trader and single bonus across directions");
    effect.per_route = true;
    Check(effect.Apply(1, 11) && effect.GetCurrentValue(1) == 9, "both directions per route");
    effect.only_inbound = true;
    Check(effect.Apply(1, 11) && effect.GetCurrentValue(1) == 6, "inbound only");
    GameCore::Trade::CityRouteInfo removed;
    game.graph.RemoveRouteByCityPair(b, a, removed);
    game.graph.RemoveRouteByCityPair(c, a, removed);
    trader.SetActiveRoute(b, d, {});
    Check(effect.Apply(1, 11) && !effect.GetCurrentValue(1), "inbound penalty requires subject trading");
    add(b, d, 1);
    Check(effect.Apply(1, 11) && effect.GetCurrentValue(1) == -5, "subject trades elsewhere");
    effect.only_inbound = false;
    Check(effect.Apply(1, 11) && effect.GetCurrentValue(1) == 3, "outbound only");
    Check(effect.Remove(1, 11) && !effect.GetCurrentValue(1), "trade removal");
}

void Grievances() {
    Game f;
    GameEffects::Effects::DiplomacyNewWarmonger direct;
    GameEffects::Effects::DiplomacyThirdPartyWarmonger others;
    Check(!direct.SupportsRemove() && !others.SupportsRemove() &&
          direct.DiplomacySimpleEffect_Initialize({}) && direct.lower_limit == -60 && direct.percent == 10 &&
          others.DiplomacySimpleEffect_Initialize({}) && others.lower_limit == -40 && others.percent == 30,
          "grievance defaults");
    DiplomacyArguments args;
    args.lower_limit = -5 * 256 - 1;
    args.percent_of_grievances = 25 * 256 + 5;
    args.percent_of_grievances_delta = 20 * 256 + 3;
    direct.Initialize(f.game, f.owner, f.definition, args);
    others.Initialize(f.game, f.owner, f.definition, args);
    direct.BeforeUpdate(2);
    others.BeforeUpdate(3);
    auto& g = f.relations;
    g.ChangeGrievanceScore(0, 1, 11, 10);
    Check(direct.Apply(1, 2) && direct.GetCurrentValue(1) == -2 &&
          others.Apply(1, 3) && !others.GetCurrentValue(1), "direct truncation and pair exclusion");
    g.ChangeGrievanceScore(0, 1, 100, 10);
    Check(direct.Apply(1, 2) && direct.GetCurrentValue(1) == -6, "direct lower cap");
    g.ChangeGrievanceScore(0, 1, -120, 10);
    Check(direct.Apply(1, 2) && !direct.GetCurrentValue(1), "negative direct ignored");
    g.ChangeGrievanceScore(2, 0, 10, 10);
    g.ChangeGrievanceScore(3, 0, -15, 10);
    g.ChangeGrievanceScore(2, 1, 40, 10);
    g.ChangeGrievanceScore(3, 1, -27, 10);
    Check(others.GetTotalGrievancesAgainst(0, 1) == 0 && others.GetTotalGrievancesAgainst(1, 0) == 13 &&
          others.Apply(1, 3) && others.GetCurrentValue(1) == -2, "signed totals floored after summing");
    f.p[0].alive_majors = {0, 1, 2};
    g.ChangeGrievanceScore(2, 1, 7, 10);
    Check(others.Apply(1, 3) && others.GetCurrentValue(1) == -6, "third party cap from living majors");
    g.ChangeGrievanceScore(2, 0, 100, 10);
    Check(others.Apply(1, 3) && !others.GetCurrentValue(1), "nonnegative delta ignored");
    Check(direct.Remove(1, 2) && others.Remove(1, 3) && !f.board.trackers[1][2].IsActive() &&
          !f.board.trackers[1][3].IsActive(), "direct and third party removal");
}
} // namespace

int main() {
    try {
        Agendas();
        Base();
        Metadata();
        Simple();
        WarningAndBinding();
        Events();
        Incursions();
        Force();
        Governments();
        OneSided();
        ThirdParty();
        FirstImpressions();
        TradeRelations();
        Grievances();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2365e40 DiplomacyArchaeology::PushTextArguments
// XP2 test 0x2434040 DiplomacyArchaeology::GetEffectNameTextKey

// XP2 test 0x2366580 DiplomacyBaseEffect::PushTextArguments

// XP2 test 0x23ac900 DiplomacyBrokenPledge::PushTextArguments
// XP2 test 0x2436b10 DiplomacyBrokenPledge::GetEffectNameTextKey

// XP2 test 0x2366990 DiplomacyBrokenPromise::PushTextArguments
// XP2 test 0x2434090 DiplomacyBrokenPromise::GetEffectNameTextKey

// XP2 test 0x2366e60 DiplomacyEspionage::PushTextArguments
// XP2 test 0x24340f0 DiplomacyEspionage::GetEffectNameTextKey

// XP2 test 0x2367050 DiplomacyForceIncursion::PushTextArguments
// XP2 test 0x2434120 DiplomacyForceIncursion::GetEffectNameTextKey

// XP2 test 0x2367300 DiplomacyGovernments::PushTextArguments

// XP2 test 0x23acae0 DiplomacyKeptPledge::PushTextArguments
// XP2 test 0x2436b40 DiplomacyKeptPledge::GetEffectNameTextKey

// XP2 test 0x23674e0 DiplomacyKeptPromise::PushTextArguments
// XP2 test 0x2434180 DiplomacyKeptPromise::GetEffectNameTextKey

// XP2 test 0x23dc300 DiplomacyNewWarmonger::PushTextArguments
// XP2 test 0x2438a70 DiplomacyNewWarmonger::GetEffectNameTextKey

// XP2 test 0x23accc0 DiplomacyNoPledge::PushTextArguments
// XP2 test 0x2436b70 DiplomacyNoPledge::GetEffectNameTextKey

// XP2 test 0x23676c0 DiplomacyNoPromise::PushTextArguments
// XP2 test 0x24341b0 DiplomacyNoPromise::GetEffectNameTextKey

// XP2 test 0x23678d0 DiplomacyOneSidedTrades::PushTextArguments
// XP2 test 0x24341e0 DiplomacyOneSidedTrades::GetEffectNameTextKey

// XP2 test 0x23acf50 DiplomacyRandomEffect::PushTextArguments
// XP2 test 0x2436ba0 DiplomacyRandomEffect::GetEffectNameTextKey

// XP2 test 0x2367c20 DiplomacySettledCities::PushTextArguments
// XP2 test 0x2434210 DiplomacySettledCities::GetEffectNameTextKey

// XP2 test 0x235f870 DiplomacySimpleEffect::PushTextArguments
// XP2 test 0x2434150 DiplomacySimpleEffect::GetEffectNameTextKey

// XP2 test 0x2368240 DiplomacyThirdPartyEffects::GetEffectNameTextKey
// XP2 test 0x2369410 DiplomacyThirdPartyEffects::PushTextArguments

// XP2 test 0x23dc6c0 DiplomacyThirdPartyWarmonger::PushTextArguments
// XP2 test 0x2438ad0 DiplomacyThirdPartyWarmonger::GetEffectNameTextKey

// XP2 test 0x2436bd0 DiplomacyTradeRelations::GetEffectNameTextKey
