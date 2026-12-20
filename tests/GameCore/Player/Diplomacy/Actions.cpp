#include "DiplomacyEffectFixture.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Player/Diplomacy/Actions.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Diplomacy;
constexpr Id pledge = 0x9c55a0d8, spy = 0xc298a89c, delegation = 0x1ec6b6b0;

void Check(bool result, const char* name) {
    if (!result) throw std::runtime_error(name);
}

struct Fixture {
    GameCore::Player::Treasury money[3]{GameCore::Player::Treasury{0}, GameCore::Player::Treasury{1}, GameCore::Player::Treasury{2}};
    Simulation::TreasuryInputs inputs;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    GameCore::Player::Congress congress[3];
    GameCore::Player::Diplomacy p[3];
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{3};
    std::array<Int, 3> alive{0, 1, 2};
    Simulation::Deals::Treaties terms{relations, {}, {}, alive};
    Simulation::Deals::Context context;
    WarContext world{context};
    ProposalEffects proposals{world};
    DiplomaticActions actions{sessions, proposals};
    Int state = 0, queries = 0;
    Fields reasons;

    Fixture() {
        context.treaties = &terms;
        context.turn = 40;
        for (Int i : alive) {
            p[i].player = i;
            p[i].alive_majors = {0, 1, 2};
            relations.players[i] = &p[i];
            context.players.emplace(i, Simulation::Deals::Player{money[i], inputs, stock});
            context.players.at(i).team = i;
            context.players.at(i).congress = proposals.congress[i] = &congress[i];
            p[i].EditBans().resize(32);
            sessions.players[i] = {};
        }
        actions.state = [&](Int a, Int b) {
            Check(a == 0 && b == 1, "directed state query");
            ++queries;
            return state;
        };
        relations.SetHasMet(0, 1, 1);
        actions.Bind();
    }

    WarRule& Allow(Id hash, Int index) {
        actions.valid_actions[0].push_back({index});
        auto& rule = world.rules[hash];
        rule.index = index;
        return rule;
    }

    bool Valid(Id action, bool notify = true) {
        return p[0].IsDiplomaticActionValid(action, 1, true, false, false, &reasons, notify, actions);
    }

    bool Reason(const char* why) const {
        return reasons.size() == 1 && reasons.front().first == 0xbd03bdd8 &&
               std::get<Id>(reasons.front().second) == GameCore::Utilities::MakeHash(why);
    }
};

void Records() {
    GameCore::Player::Diplomacy p;
    GameCore::Player::PromiseData empty;
    Check(!empty.turn && !empty.refused && !empty.broken && !empty.reported && !empty.repeated &&
          empty.broken_turn == -1 && !GameCore::Player::IncursionData{}.turn, "record defaults");
    Int turn = 77;
    bool broken = true, refused = true;
    Check(!p.IsPromiseMade(1, spy, &turn, &broken, &refused) && !p.GetLastPromiseMade(1, spy, &turn, &broken)
          && turn == 77 && broken && refused, "failed queries preserve outputs");
    p.ClearPromiseData(1);
    p.ClearPromiseData(1, spy);
    p.ClearLastPromiseData(1);
    p.ClearIncursionData(1);
    p.ClearIncursionData(1, spy);
    Check(p.promises.empty() && p.last_promises.empty() && p.incursions.empty(), "clear avoids insertion");

    auto& current = p.promises[1][spy];
    current.turn = -5;
    current.refused = true;
    Check(p.IsPromiseMade(1, spy, &turn, &broken, &refused) && turn == -5 && !broken && refused &&
          !p.IsPromiseMade(1, pledge), "current record includes refusals");
    auto& last = p.last_promises[1][spy];
    last.broken = last.refused = true;
    p.RecordLastPromiseData(1, spy, 20);
    Check(!p.GetLastPromiseMade(1, spy, &turn, &broken) && turn == -5 && !broken, "history excludes refused");
    last.refused = false;
    Check(p.GetLastPromiseMade(1, spy, &turn, &broken) && turn == 20 && broken, "record preserves history flags");
    p.promises[1][pledge].turn = 22;
    p.ClearPromiseData(1, spy);
    Check(!p.IsPromiseMade(1, spy) && p.IsPromiseMade(1, pledge) && p.GetLastPromiseMade(1, spy),
          "one current record removed");
    p.ClearPromiseData(1);
    p.ClearLastPromiseData(1);
    Check(p.promises.at(1).empty() && p.last_promises.at(1).empty(), "clear retains outer rows");

    for (Int t : {9, 7, 10, 9, -2}) p.AddIncursionData(1, spy, t);
    p.AddIncursionData(1, 0x84c5abf2, -999);
    p.AddIncursionData(2, spy, 1);
    std::vector<GameCore::Player::IncursionData> out(1);
    Check(!p.GetIncursionsSince(1, pledge, -1, &out) && p.GetIncursionsSince(1, spy, 7, &out) == 3 &&
          out.size() == 4 && out[0].turn == 0 && out[1].turn == 9 && out[2].turn == 10 && out[3].turn == 9,
          "strict cutoff appends duplicates in insertion order");
    Check(GetNumberOfTurnsIncurionIsRemembered(spy) == 50 &&
          GetNumberOfTurnsIncurionIsRemembered(0x84c5abf2) == -1, "incursion age limits");
    p.UpdateIncursionData(59);
    Check(p.GetIncursionsSince(1, spy, -100) == 3 && p.GetIncursionsSince(1, 0x84c5abf2, -1000) == 1 &&
          p.incursions.at(2).at(spy).empty(), "boundary retained while older rows erased");
    p.ClearIncursionData(1, spy);
    Check(!p.incursions.at(1).contains(spy) && p.incursions.at(1).size() == 1, "erase one type");
    p.ClearIncursionData(1);
    Check(p.incursions.at(1).empty(), "clear all types");
}

void Incursions() {
    Fixture f;
    auto& owner = f.p[0];
    auto& effects = f.proposals;
    auto& log = f.relations.grievance_log;
    effects.promise_rules = {{spy, 0, 3, 7}, {spy, 0, 100, 100}};
    effects.broken_promise_multiplier = 150;
    Check(GetPromiseComplianceAllowanceTurns(pledge) == 5 && !GetPromiseComplianceAllowanceTurns(spy) &&
          GetPromiseCompletionTurns(pledge) == 30 && GetPromiseCompletionTurns(spy) == 30 &&
          GetPromiseCompletionTurns(123) == 7, "allowance and expiry are independent");
    owner.BreakPromise(1, spy, effects);
    Check(owner.promises.empty(), "break ignores absent record");
    auto& pledge_data = owner.promises[1][pledge];
    pledge_data.turn = 35;
    owner.UpdatePromise(1, pledge, effects);
    Check(!pledge_data.broken, "allowance inclusive");
    --pledge_data.turn;
    owner.UpdatePromise(1, pledge, effects);
    Check(pledge_data.broken && pledge_data.broken_turn == 40 && log.empty(), "missing rule still breaks");

    auto& data = owner.promises[1][spy];
    data.turn = 40;
    owner.UpdatePromise(1, spy, effects);
    Check(!data.broken, "same-turn allowance");
    f.context.turn = 41;
    owner.UpdatePromise(1, spy, effects);
    Check(data.broken && data.broken_turn == 41 && !data.repeated && log.size() == 1 &&
          log.back().amount == 14 && log.back().reason == "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BROKEN",
          "first grievance uses separately truncated refusal and incursion");
    f.context.turn = 42;
    owner.BreakPromise(1, spy, effects);
    Check(data.broken_turn == 41 && log.size() == 2 && log.back().amount == 10, "subsequent breach");
    data.refused = true;
    owner.BreakPromise(1, spy, effects);
    Check(data.repeated && log.back().amount == 7 &&
          log.back().reason == "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BEHAVIOR_CONTINUED", "refusal unscaled");
    auto& unknown = owner.promises[1][99];
    unknown.refused = true;
    owner.BreakPromise(1, 99, effects);
    Check(unknown.broken && !unknown.repeated && log.size() == 3, "zero grievance omits repeat flag");
}

void PromiseEvents() {
    Fixture f;
    auto& owner = f.p[0];
    auto& w = f.world;
    auto& counts = owner.EditBlackboard();
    counts.ChangeBrokenPromisesOn(2, -1, 9);
    counts.ChangeBrokenPledgesOn(2, -2);
    counts.ChangeKeptPromisesOn(2, INT32_MAX);
    counts.ChangeKeptPromisesOn(2, 1);
    counts.ChangeKeptPledgesOn(2, 4);
    Check(counts.broken_promise_count[2] == -1 && counts.GetBrokenPromiseTurn(2) == 9 &&
          counts.broken_pledge_count[2] == -2 && counts.kept_promises[2] == INT32_MIN &&
          counts.kept_pledges[2] == 4, "signed changes and breach turn");
    std::string trace;
    std::vector<Id> notices;
    w.promise_notice = [&](Id id, Int recipient, Int other, Id) {
        Check(other == 1 - recipient, "notification pair");
        notices.push_back(id);
        trace += recipient ? 'T' : 'O';
    };
    w.promise_broken = [&](Int, Int, Id) { trace += 'B'; };
    w.log_broken = [&](Int, Int, Id, bool first) { trace += first ? 'b' : 'r'; };
    w.promise_kept = [&](Int, Int, Id) { trace += 'K'; };
    w.log_kept = [&](Int, Int, Id) { trace += 'k'; };
    owner.OnPromiseBroken(1, pledge, 32, w);
    owner.OnPromiseKept(1, pledge, w);
    Check(trace == "TOTO" && notices == std::vector<Id>{0xea548bec, 0x1c2e5926, 0x56f0fe85, 0xaeef8a78} &&
          counts.broken_pledge_count[1] == 1 && counts.kept_pledges[1] == 1 &&
          counts.GetBrokenPromiseTurn(1) == -1, "pledge emits its own notices without promise events");
    trace.clear();
    notices.clear();
    owner.OnPromiseBroken(1, spy, 35, w);
    owner.OnPromiseBehaviorRepeated(1, spy, w);
    owner.OnPromiseKept(1, spy, w);
    Check(trace == "TOBbTOBrTOKk" && counts.broken_promise_count[1] == 1 && counts.kept_promises[1] == 1 &&
          counts.GetBrokenPromiseTurn(1) == 35 &&
          notices == std::vector<Id>{0x333ddd8f, 0xd0f64cea, 0x333ddd8f, 0xd0f64cea, 0x8a2e01b6, 0x7786dc1b},
          "broken, repeated and kept callbacks");

    trace.clear();
    auto& current = owner.promises[1];
    current[3].turn = 33;
    current[4].turn = 33;
    current[4].refused = true;
    current[spy].turn = 11;
    current[spy].broken = true;
    current[spy].repeated = true;
    owner.AddIncursionData(1, spy, -11);
    w.promise_broken = [&](Int, Int, Id type) {
        Check(type == spy && current.at(spy).reported && current.at(spy).repeated &&
              current.contains(3) && current.contains(4), "reported before dispatch, delayed erase per player");
        trace += 'B';
    };
    owner.OnPlayerTurnStart(1, 40, w);
    Check(trace.empty() && current.size() == 3 && owner.GetIncursionsSince(1, spy, -12), "other turn ignored");
    owner.OnPlayerTurnStart(0, 40, w);
    Check(trace == "TOKkTOBb" && current.size() == 1 && current.at(spy).reported && current.at(spy).repeated &&
          !owner.GetIncursionsSince(1, spy, -12), "owner processes in unsigned type order, then trims");
    w.promise_broken = [&](Int, Int, Id) { trace += 'B'; };
    owner.ProcessPromises(40, w);
    Check(!current.at(spy).repeated && trace == "TOKkTOBbTOBr", "repeated behavior consumed once");
    owner.ProcessPromises(41, w);
    Check(current.empty() && trace == "TOKkTOBbTOBr" && counts.GetBrokenPromiseTurn(1) == 40,
          "expired breach clears without new events");
}

void Effects() {
    Fixture f;
    auto& player = f.p[0];
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.diplomacy = &player;
    Simulation::Contact::Manager contacts{live.game, f.relations, f.sessions, 4};
    DiplomacyState state{contacts, f.proposals};
    player.state = &state;
    using Simulation::Test::DiplomacyProduct;
    using Simulation::Test::DiplomacyRow;
    using namespace GameCore::Definitions;
    namespace def = GameCore::Definition;
    DiplomacyRow(GetDiplomaticActionDefinitions(), &def::DiplomaticAction::SetDiplomaticActionType, "SIX", 6);
    DiplomacyRow(GetDiplomaticActionDefinitions(), &def::DiplomaticAction::SetDiplomaticActionType, "THREE", 3);
    DiplomacyRow(GetDiplomaticActionDefinitions(), &def::DiplomaticAction::SetDiplomaticActionType, "FOUR", 4);
    DiplomacyRow(GetCivilizationDefinitions(), &def::Civilization::SetCivilizationType, "CIV_THREE", 3);
    DiplomacyRow(GetCivicDefinitions(), &def::Civic::SetCivicType, "CIVIC_EIGHT", 8);
    DiplomacyRow(GetTechnologyDefinitions(), &def::Technology::SetTechnologyType, "TECH_NINE", 9);
    auto effect = DiplomacyProduct<GameEffects::Effects::AddDiploActionOverride>(live, {});
    Int civic = 88, tech = 77;
    Check(!player.GetDiploActionPrereqOverride(0, civic, tech) && civic == 88 && tech == 77, "miss untouched");
    Check(effect->Apply(live.recipient, 0) && player.GetDiploActionPrereqOverride(0, civic, tech) &&
          civic == -1 && tech == -1 && !effect->SupportsRemove(), "override defaults");
    player.EditActionOverrides().clear();
    live.definition->arguments = {{"DiplomaticAction", "SIX"}, {"CivicType", "CIVIC_EIGHT"}, {"TechnologyType", "TECH_NINE"}};
    player.AddDiploActionPrereqOverride(6, 4, 7);
    Check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) && !effect->Remove(live.recipient, 0) &&
          player.ActionOverrides().size() == 2 && player.GetDiploActionPrereqOverride(6, civic, tech) &&
          civic == 4 && tech == 7 && int(player.ActionOverrides()[1].m_eTechType) == 9, "permanent first match");

    auto ban = DiplomacyProduct<GameEffects::Effects::AdjustBannedDiplomaticActions>(live,
        {{"DiplomaticActionType", "THREE"}, {"Banned", "1"}});
    player.ChangeBannedDiploActions(3, INT32_MAX);
    Check(ban->Apply(live.recipient, 0) && player.Bans()[3] == INT32_MIN &&
          ban->Remove(live.recipient, 0) && player.Bans()[3] == INT32_MAX, "ban wraps and reverses");
    live.definition->arguments = {{"DiplomaticActionType", "FOUR"}};
    Check(ban->Initialize(live.params) && ban->Apply(live.recipient, 0) && player.Bans()[4] == -1 &&
          ban->Remove(live.recipient, 0) && !player.Bans()[4], "unban can go negative");

    auto specific = DiplomacyProduct<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>(live,
        {{"DiplomaticActionType", "FOUR"}, {"CivilizationType", "CIV_THREE"}});
    player.AddBannedDiploActionsSpecificCivilizations(4, 3);
    player.AddBannedDiploActionsSpecificCivilizations(1, 3);
    player.AddBannedDiploActionsSpecificCivilizations(4, 1);
    Check(specific->Apply(live.recipient, 0) && player.CivilizationBans().size() == 4 &&
          specific->Remove(live.recipient, 0) && player.CivilizationBans() == eastl::vector<GameCore::Player::BannedDiploActionsSpecificCivilizations>{{1,3}, {4,1}},
          "all duplicate matches removed with survivor order");
    player.RemoveBannedDiploActionsSpecificCivilizations(4, 1);
    Check(player.CivilizationBans().size() == 1 && int(player.CivilizationBans().front().m_eDiploAction) == 1, "direct pair removal");
}

void DelegationFixture() {
    Fixture f;
    auto& rule = f.Allow(delegation, 6);
    rule.cost = 25;
    rule.no_delegation = true;
    f.sessions.players[1].ai = true;
    f.actions.Bind();
    Check(f.actions.GetIndex(6) == 6 && f.actions.GetIndex(delegation) == 6 &&
          f.actions.GetIndex(0xabcdef12) == -1 && !f.Valid(1), "index and hash resolution");
    // linux-diplomatic-delegation/native-accept-2/action/delegation-setup.json
    auto ordinary = [&] {
        return f.p[0].IsDiplomaticActionValid(6, 1, true, false, false, nullptr, true, f.actions);
    };
    f.money[0].SetGoldBalance(2560);
    Check(f.actions.GetDiplomaticActionCost(delegation) == 25 && !ordinary() && !f.Valid(6) && !f.queries &&
          f.Reason("LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_GOLD"), "unfunded archived delegation");
    f.money[0].SetGoldBalance(25 * 256 - 1);
    Check(!f.Valid(delegation) && !f.queries, "fractional shortfall");
    f.money[0].SetGoldBalance(12800);
    Check(ordinary() && f.queries == 1 && f.money[0].GetGoldBalance() == 12800, "funded archived delegation");
    f.proposals.response = [](const GameCore::Diplomacy::Action::Instance&, Int) { return 1; };
    f.sessions.Dispatch(GameCore::Diplomacy::Action::SetDelegation::CreateAction(0, 1, true));
    Check(f.money[0].GetGoldBalance() == 6400 && f.money[1].GetGoldBalance() == 6400 &&
          f.p[0].HasDelegationAt(1) && !f.Valid(delegation) && f.queries == 1, "same cost on delivery and duplicate rejection");
    f.relations.speed.cost_percent = 150;
    Check(f.actions.GetDiplomaticActionCost(delegation) == 35, "speed then divisor");
    rule.cost = -11;
    Check(f.actions.GetDiplomaticActionCost(delegation) == -15, "signed remainder");
}

void Prerequisites() {
    Fixture f;
    auto& rule = f.Allow(delegation, 6);
    GameCore::Game::Culture civics;
    Simulation::Test::SetResearchNodes(civics, {{0}, {1}, {2}});
    civics.definitions = {{10}, {10}, {10}};
    GameCore::Player::Culture a{civics}, b{civics};
    f.actions.civics = &civics;
    f.actions.culture[0] = &a;
    f.actions.culture[1] = &b;
    GameCore::Game::Techs graph;
    Simulation::Test::SetResearchNodes(graph, {{0}, {1}});
    graph.definitions = {{10}, {10}};
    GameCore::Player::Techs x{graph}, y{graph};
    f.relations.technologies = &graph;
    f.relations.sources[0].techs = &x;
    f.relations.sources[1].techs = &y;
    rule.initiator_civic = rule.target_civic = rule.initiator_tech = rule.target_tech = 0;
    rule.obsolete_civic = 2;
    a.acquired[1] = b.acquired[1] = x.acquired[1] = y.acquired[1] = true;
    Check(!f.Valid(6), "missing original prerequisite");
    f.p[0].AddDiploActionPrereqOverride(6, 1, 1);
    f.p[1].AddDiploActionPrereqOverride(6, 1, 1);
    Check(!f.Valid(6), "target civic cannot use override");
    b.acquired[0] = true;
    Check(!f.Valid(6), "target tech cannot use override");
    y.acquired[0] = true;
    Check(f.Valid(6), "both owner overrides");
    a.acquired[2] = true;
    Check(!f.Valid(6), "obsolete civic");
    a.acquired[2] = false;
    f.p[0].EditActionOverrides()[0].m_eTechType = GameCore::TechTypes(-1);
    Check(!f.Valid(6), "civic override does not cover missing tech");
    x.acquired[0] = a.acquired[0] = true;
    Check(f.Valid(6), "native requirements supersede absent override");
}

void Eligibility() {
    Fixture f;
    auto& owner = f.p[0];
    auto& r = f.relations;
    auto& rule = f.Allow(delegation, 6);
    auto& target = f.world.players[1];
    f.actions.paused = true;
    Check(!f.Valid(6) && f.Valid(6, false), "pause follows notification flag");
    f.sessions.players[0].ai = true;
    Check(f.Valid(6), "pause permits nonhuman");
    f.actions.paused = false;
    f.actions.valid_actions[0] = {{6, true}};
    Check(!f.Valid(6), "team-only checks permanent alliance");
    f.context.players.at(1).team = 0;
    Check(!f.Valid(6), "same team insufficient");
    r.SetPermanentAlliance(0, 1, 1);
    Check(f.Valid(6), "team-only with permanent alliance");
    r.permanent[r.index(0, 1)] = false;
    r.SetHasDeclaredFriendship(0, 1, false, 2);
    f.actions.valid_actions[0].push_back({6});
    rule.same_team = true;
    Check(f.Valid(6), "later state action satisfies query");
    f.context.players.at(1).team = 1;
    Check(!f.Valid(6), "explicit team required");
    rule.same_team = false;
    rule.no_embassy = rule.no_open_borders = rule.no_denunciation = rule.no_friendship = true;
    rule.no_research = rule.no_pact = true;
    owner.embassy[1] = true;
    Check(!f.Valid(6), "existing embassy");
    owner.embassy[1] = false;
    owner.open_borders_from[1] = 1;
    Check(f.Valid(6), "reverse borders do not block");
    f.p[1].open_borders_from[0] = -1;
    Check(!f.Valid(6), "outgoing borders");
    f.p[1].open_borders_from[0] = 0;
    owner.denounced_turn[1] = 0;
    Check(!f.Valid(6), "denunciation");
    owner.ResetDenouncement(1);
    r.SetHasDeclaredFriendship(0, 1, true, 4);
    Check(!f.Valid(6), "friendship");
    r.SetHasDeclaredFriendship(0, 1, false, 4);
    r.SetResearchAgreementTech(0, 1, 0, 4);
    Check(!f.Valid(6), "research agreement");
    r.SetResearchAgreementTech(0, 1, -1, 4);
    r.SetIsInDefensivePact(0, 1, true, 4);
    Check(!f.Valid(6), "pact");
    r.SetIsInDefensivePact(0, 1, false, 4);
    f.context.players.at(1).team = 0;
    Check(!f.Valid(6), "team blocks pact");
    f.context.players.at(1).team = 1;
    Check(f.Valid(6), "all exclusivity checks pass");

    f.state = -1;
    Check(!f.world.action_valid(0, 6, 1, false, false, true, nullptr, false), "negative state never skipped");
    f.state = 1;
    Check(!f.Valid(6) && f.world.action_valid(0, 6, 1, false, false, true, nullptr, false), "state override");
    f.context.players.at(1).major = false;
    Check(f.Valid(6), "mixed major and minor");
    f.context.players.at(1).major = true;
    f.world.rules[0x4802dde8] = {4};
    Check(f.Valid(4, false) && !f.Valid(4), "special response bypasses state table but needs notification");
    f.state = 0;
    f.Allow(0x00eb1858, 1);
    f.sessions.deals_enabled = false;
    Check(!f.Valid(1, false), "manager deal gate");
    GameCore::Reporting::Notification::PlayerNotifications list;
    list.records.push_back({.type = 0xe661da67, .id = 7});
    f.sessions.players[1].notifications = &list;
    f.sessions.players[1].notices[7] = {0, GameCore::Diplomacy::Action::SetDelegation::action_type};
    Check(!f.Valid(6) && owner.IsDiplomaticActionValidIgnoringNotifications(6, 1, false, false, false,
          nullptr, f.world), "pending reverse notification");
    owner.ChangeBannedDiploActions(6, 1);
    Check(!f.Valid(6, false), "count ban");
    owner.ChangeBannedDiploActions(6, -1);
    owner.AddBannedDiploActionsSpecificCivilizations(6, 8);
    target.civilization = 8;
    Check(!f.Valid(6, false), "civilization ban");
    target.civilization = 7;
    Check(f.Valid(6, false), "other civilization unaffected");
}

void AllianceAndWar() {
    Fixture f;
    auto& r = f.relations;
    auto& rule = f.Allow(0x6932036b, 3);
    rule.alliance_type = 0;
    Check(f.Valid(3), "alliance free");
    r.SetIsAllied(0, 2, 0, 2);
    Check(!f.Valid(3) && f.Reason("LOC_DIPLOACTION_INVALID_REASON_YOU_HAVE_THIS_ALLIANCE"), "owner slot");
    r.SetIsAllied(0, 2, -1, 2);
    r.SetIsAllied(1, 2, 0, 2);
    Check(!f.Valid(3) && f.Reason("LOC_DIPLOACTION_INVALID_REASON_THEY_HAVE_THIS_ALLIANCE"), "target slot");
    r.SetIsAllied(1, 2, -1, 2);
    r.SetIsAllied(0, 1, 1, 16);
    Check(!f.Valid(3), "already allied in a different type");
    rule.alliance_type = -1;
    rule.requires_alliance = rule.alliance_ending = true;
    r.alliance_limit = 30;
    Check(!f.Valid(3), "six turns is too soon");
    ++f.context.turn;
    Check(f.Valid(3), "five turns allowed");
    r.SetIsAllied(0, 1, -1, 41);
    Check(!f.Valid(3), "alliance required");

    auto& formal = f.Allow(0x1379da9e, 4);
    formal.denouncement_turns = 3;
    Check(!f.Valid(4) && f.Reason("LOC_DIPLOMACY_ACTION_FAILURE_REASON_NO_DENOUNCEMENT") &&
          f.world.action_valid(0, 4, 1, true, true, false, nullptr, false), "denouncement flag");
    f.p[0].denounced_turn[1] = 39;
    Check(!f.Valid(4) && f.Reason("LOC_DIPLOMACY_ACTION_FAILURE_REASON_DENOUNCEMENT_TOO_RECENT"),
          "delay from rule");
    f.p[0].denounced_turn[1] = 38;
    Check(f.Valid(4), "inclusive cutoff");
    auto& peace = f.Allow(0x209afa81, 5);
    peace.converted_city = true;
    f.p[0].EditBans()[5] = 1;
    f.terms.permanent_war = true;
    Check(!f.Valid(5) && f.Reason("LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_WITHOUT_END"), "peace gate");
    f.terms.permanent_war = false;
    Check(f.Valid(5), "peace returns before generic bans or conversions");
    f.Allow(0xe6955567, 7).no_friendship = true;
    auto friend_action = GameCore::Diplomacy::Action::SetFriend::CreateAction(0, 1, true, false);
    Check(f.proposals.ValidFriend(friend_action), "friendship callback resolves action hash");
    r.SetHasDeclaredFriendship(0, 1, true, 1);
    Check(!f.proposals.ValidFriend(friend_action), "bound proposal validates live state");
}

void Conditions() {
    Fixture f;
    auto& rule = f.Allow(delegation, 0);
    rule.converted_city = true;
    Check(!f.Valid(0), "converted city missing");
    f.p[0].EditConvertedCities()[1] = true;
    Check(f.Valid(0), "conversion direction");
    rule.occupied_city = true;
    GameCore::AI::Diplomatic occupation;
    f.relations.sources[1].occupation = &occupation;
    Check(!f.Valid(0), "occupied city missing");
    occupation.SetOccupyingOriginalCity(0, true);
    Check(f.Valid(0), "occupation direction");
    rule.occupied_friendly_city = true;
    occupation.SetOccupyingOriginalCity(2, true);
    Check(!f.Valid(0), "occupied nonfriend");
    f.relations.SetHasDeclaredFriendship(0, 2, true, 1);
    Check(f.Valid(0), "occupied friend");
    rule.war_on_allied_city_state = true;
    f.world.alive_minors = {2};
    f.context.players.at(2).suzerain = 0;
    Check(!f.Valid(0), "peace with city-state");
    f.relations.war_types[f.relations.index(1, 2)] = Int(War::formal);
    Check(f.Valid(0), "war with allied city-state");
    rule.lead = 2;
    Check(!f.Valid(0), "insufficient era lead");
    f.world.players[0].chronology = 2;
    Check(f.Valid(0), "inclusive lead");
    rule.adjacent_empires = true;
    Check(!f.Valid(0), "adjacency");
    f.world.adjacent_cities = 0;
    Check(f.Valid(0), "zero adjacency limit");
    rule.golden_commemoration = 0;
    Check(!f.Valid(0), "golden age commemoration missing");
}

void Warnings() {
    Fixture f;
    auto& owner = f.p[0];
    int index = 0;
    for (const auto& [hash, type] : std::array<std::pair<Id, Id>, 4>{{
        {0x85e6ef32, 0x1347b09f}, {0x9cc51404, spy}, {0xe05bb2e3, 0xef5ea8c1}, {0x7a8b5428, 0xfadf5055}
    }}) {
        auto& rule = f.Allow(hash, index++);
        Check(!f.Valid(hash), "warning without incursion");
        owner.AddIncursionData(1, type, 0);
        Check(f.Valid(hash), "no history defaults to minus one");
        owner.RecordLastPromiseData(1, type, 1);
        owner.AddIncursionData(1, type, 1);
        Check(!f.Valid(hash), "same turn as history");
        owner.AddIncursionData(1, type, 2);
        Check(f.Valid(hash), "later than history");
        auto& data = owner.promises[1][type];
        data.turn = 2;
        data.broken = data.refused = true;
        Check(!f.Valid(hash), "current promise overrides history even if refused");
        owner.AddIncursionData(1, type, 3);
        rule.favor_cost = 5;
        rule.required_promise = pledge;
        f.congress[0].favor = 4;
        Check(!f.Valid(hash) && f.Reason("LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_FAVOR"),
              "live Congress favor");
        f.congress[0].favor = 5;
        Check(f.Valid(hash), "missing required promise leaves both output flags false");
        rule.required_promise = type;
        Check(f.Valid(hash), "successful required promise lookup skips both output flags");
    }
}

void CasusBelli() {
    Fixture f;
    auto& owner = f.p[0];
    auto& w = f.world;
    const std::array<Id, 9> hashes{0x254de4ea, 0xb79338fa, 0x3d16f838, 0x49ec28f1, 0x79083542,
                                   0x8ae1da02, 0x15b9a4db, 0x01d50f1c, 0x64219cd1};
    for (Int i = 0; i < 9; ++i) f.Allow(hashes[i], i);
    std::vector<Id> sent;
    w.casus_notice = [&](Id notice, Int recipient, Int other, Id cause) {
        Check(notice == 0xa31e220b && recipient == 0 && other == 1, "casus notice direction");
        sent.push_back(cause);
    };
    owner.denounced_turn[1] = 1;
    owner.denounce_limit = 100;
    owner.EditConvertedCities()[1] = true;
    w.rules[hashes[4]].lead = 2;
    owner.UpdateAvailableCasusBelli(w);
    Check(sent == std::vector<Id>{War::holy} && owner.available_casus_belli[1][0], "live war eligibility");
    w.players[0].chronology = 2;
    owner.DoTurn(40);
    Check(sent == std::vector<Id>{War::holy, War::colonial} && owner.available_casus_belli[1][4],
          "upkeep emits only new causes");
    std::vector<Int> order;
    w.action_valid = [&](Int actor, Int action, Int target, bool first, bool second, bool third,
                         Fields* reasons, bool notifications) {
        Check(!actor && target == 1 && !first && !second && !third && !reasons && notifications,
              "met majors and flags");
        order.push_back(action);
        return true;
    };
    owner.available_casus_belli[1] = {};
    owner.available_casus_belli[2][2] = true;
    sent.clear();
    owner.UpdateAvailableCasusBelli(w);
    Check(order == std::vector<Int>{4,0,2,3,1,5,6,7,8} &&
          sent == std::vector<Id>{War::colonial, War::holy, War::liberation, War::protectorate,
                                  War::reconquest, War::territorial, War::golden, War::retribution,
                                  War::ideological} && owner.available_casus_belli[2][2],
          "native notice order and untouched unmet player");
    sent.clear();
    owner.available_casus_belli[1] = {};
    owner.at_war[1] = true;
    f.relations.war_types[f.relations.index(0, 1)] = Int(War::formal);
    owner.UpdateAvailableCasusBelli(w);
    Check(sent == std::vector<Id>{War::reconquest} && owner.available_casus_belli[1][0],
          "reconquest omits the redundant war test, all flags still written");
}
} // namespace

int main() try {
    Records();
    Incursions();
    PromiseEvents();
    Effects();
    DelegationFixture();
    Prerequisites();
    Eligibility();
    AllianceAndWar();
    Conditions();
    Warnings();
    CasusBelli();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
