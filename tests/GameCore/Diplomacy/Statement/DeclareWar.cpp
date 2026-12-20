#include "GameCore/City/Growth.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Diplomacy;
using Reason = WarFailure::Reason;

void check(bool value, const char* description) {
    if (!value) throw std::runtime_error(description);
}

struct Game {
    GameCore::Player::Treasury money{0};
    Simulation::TreasuryInputs gold;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    GameCore::Player::Diplomacy p[5];
    GameCore::Game::DiplomaticRelations relations{5};
    std::array<Int, 5> alive{2, 0, 3, 1, 4};
    Simulation::Deals::Treaties terms{relations, {}, {}, alive};
    Simulation::Deals::Context context;
    WarContext world{context};
    GameCore::Diplomacy::Manager sessions;

    Game() {
        context.turn = 20;
        context.treaties = &terms;
        for (Int id : alive) {
            p[id].player = id;
            relations.players[id] = &p[id];
            context.players.emplace(id, Simulation::Deals::Player{money, gold, stock});
            sessions.players[id] = {};
        }
        sessions.local_player = 0;
        sessions.ever_alive.assign(alive.begin(), alive.end());
        world.Bind(sessions);
    }
};

void JointWarTypes() {
    Game g;
    auto& owner = g.p[0];
    auto& world = g.world;
    Fields reasons;
    std::vector<Int> actors;
    bool expect_formal = false;
    world.action_valid = [&](Int actor, Int action, Int target, bool first, bool second, bool third,
                             Fields* out, bool notifications) {
        check(!first && !notifications && target == 2, "notification flags and target");
        if (out) {
            check(out == &reasons && second && !third, "override first flag and forward other parameters");
            return true;
        }
        check(action == (expect_formal ? 7 : 9) && second == expect_formal && third == expect_formal,
              "formal third-party flags and action index");
        actors.push_back(actor);
        return actor == 1 || expect_formal;
    };
    check(owner.IsDiplomaticActionValidIgnoringNotifications(9, 2, true, true, false, &reasons, world),
          "notification wrapper");
    world.rules[0x1379da9e] = {7};
    world.rules[0x254de4ea] = {9};
    check(owner.IsJointWarTypeAllowed(War::holy, 1, 2, world) && actors == std::vector<Int>{0, 1},
          "try partner after owner");
    actors.clear();
    check(g.terms.actions == &world &&
          g.relations.player(1).IsJointWarTypeAllowed(War::holy, 0, 2, world) &&
          actors == std::vector<Int>{1}, "treaties bind the live WarContext for direct validation");
    actors.clear();
    check(!owner.IsJointWarTypeAllowed(War::surprise, 1, 2, world) &&
          !owner.IsJointWarTypeAllowed(War::joint, 1, 2, world) &&
          !owner.IsJointWarTypeAllowed(War::holy, -1, 2, world), "unsupported types or invalid partner");
    g.context.players.at(2).alive = false;
    check(!owner.IsJointWarTypeAllowed(War::holy, 1, 2, world), "dead target");
    g.context.players.at(2).alive = true;
    g.context.players.at(1).major = false;
    check(!owner.IsThirdPartyWarTypeAllowed(War::holy, 1, 2, world), "minor partner");
    g.context.players.at(1).major = true;
    auto& type = g.relations.war_types[g.relations.index(1, 2)];
    type = Int(War::surprise);
    check(!owner.IsThirdPartyWarTypeAllowed(War::surprise, 1, 2, world), "surprise disallowed even if current");
    type = Int(War::emergency);
    check(owner.IsThirdPartyWarTypeAllowed(War::emergency, 1, 2, world) && actors.empty(),
          "other matching war bypasses cause lookup");
    check(!owner.IsThirdPartyWarTypeAllowed(War::holy, 1, 2, world) && actors == std::vector<Int>{0},
          "third-party uses only owner");
    expect_formal = true;
    check(owner.IsThirdPartyWarTypeAllowed(War::formal, 1, 2, world), "formal third-party exception");
}

void WarmongerPoints() {
    Game g;
    auto& a = g.p[0];
    auto& w = g.world;
    w.rules[0x1379da9e] = {1};
    w.rules[0x1379da9e].warmonger_percent = 50;
    w.rules[0x236dda8a] = {2};
    w.rules[0x236dda8a].warmonger_percent = 90;
    check(a.ComputeDOWWarmongerPoints(1, War::formal, w) == 50 &&
          a.ComputeDOWWarmongerPoints(1, War::joint, w) == 90 &&
          !a.ComputeDOWWarmongerPoints(1, War::holy, w) && !a.ComputeDOWWarmongerPoints(1, War::pact, w),
          "dedicated joint action and missing definitions");
    a.SetMaxWarmongerPercent(65);
    check(a.ComputeDOWWarmongerPoints(2, War::joint, w) == 65, "cap after lookup");
    a.SetMaxWarmongerPercent(-3);
    check(a.ComputeDOWWarmongerPoints(2, War::emergency, w) == -3, "cap applies to fallback zero");
    w.reduction_denounced = 30;
    w.reduction_at_war = 75;
    check(a.AdjustAnyWarmongerByFriendship(19, 1, w) == 19, "neutral");
    g.p[1].denounced_turn[0] = 1;
    check(a.AdjustAnyWarmongerByFriendship(19, 1, w) == 14, "denounced by target");
    g.p[1].ResetDenouncement(0);
    a.denounced_turn[1] = 1;
    check(a.AdjustAnyWarmongerByFriendship(-19, 1, w) == -14, "negative truncation");
    g.relations.war_types[g.relations.index(0, 1)] = Int(War::formal);
    check(a.AdjustAnyWarmongerByFriendship(19, 1, w) == 5, "war takes precedence");
}

void CombatBindings() {
    struct Health : Simulation::Combat::HealthEffects {
        using Unit = Simulation::Combat::MeleeUnit;
        void Kill(Unit&, bool, Int) override {}
        void DamageChanged(const Unit&, Int, Int, Int) override {}
        bool HealOperationAtFront(const Unit&) override { return false; }
        void ClearOperations(Unit&) override {}
        void UnitHealed(const Unit&, Int, Int) override {}
    } health;
    Game g;
    Simulation::Test::ConstructionFixture live;
    GameCore::Map::Player::Visibility::Manager visibility{live.game};
    GameCore::Unit::Sight::Manager sight{live.grants, live.yields, visibility};
    GameCore::Formation::Instance formation{};
    GameCore::Rules::Players::Shared::Instance placement{live.map, formation, live.grants.State(0).movement.units, 0, 0};
    Simulation::CityRangeAttack::Manager combat{sight, placement, health, {}, {}, {}};
    g.world.BindCombat(combat);
    live.game.lists.majors = {0, 2, 3};
    live.config.slots[1].level = Simulation::Initialization::major;
    live.processor.players[1].valid = true;
    placement.players[1] = {&live.grants.State(1).movement, true, true};
    g.relations.war_types[g.relations.index(0, 1)] = Int(War::formal);
    g.relations.war_types[g.relations.index(3, 1)] = Int(War::formal);
    g.relations.SetIsAllied(0, 3, 0, 1);
    g.relations.SetIsAllied(2, 3, 0, 1);
    placement.relations = g.relations;
    auto& a = g.p[0];
    Int plunder = 91;
    check(a.GetJointWarPlunderPartners(1, plunder, combat).empty() && plunder == 91,
          "no provider preserves output");
    a.ChangeJointWarPlunderMultiplier(7);
    g.p[3].ChangeJointWarExperienceRange(2);
    g.p[3].ChangeJointWarPlunderMultiplier(-2);
    check(a.GetJointWarPlunderPartners(1, plunder, combat) == std::vector<Int>{0, 3} && plunder == -2,
          "last provider selected by range supplies negative plunder and excludes peaceful ally");
    g.world.rules[0x1379da9e].warmonger_percent = 40;
    a.ChangeOverallWarWearinessMultiplier(4);
    a.ChangeEnemyWarWearinessMultiplier(6);
    a.ChangeDomesticWarWearinessMultiplier(-9);
    const auto rates = combat.weariness(0, 1);
    check(&rates.diplomacy == &a && rates.declaration_points == 40 && rates.overall_percent == 4 &&
          rates.enemy_percent == 6 && rates.domestic_percent == -9, "live combat modifiers");
}

void Statements() {
    auto empty = GameCore::Diplomacy::Statement::DeclareWar::Create(0xeabd49ad);
    check(empty->from == -1 && empty->to == -1 && empty->session == UINT32_MAX &&
          empty->initiator == -1 && GameCore::Diplomacy::Statement::DeclareWar::IsValid() && !GameCore::Diplomacy::Statement::DeclareWar::ActionRequiresResponse() &&
          GameCore::Diplomacy::Statement::DeclareWar::GetActionType() == 0x44001a67, "declaration defaults and notification metadata");
    Game g;
    auto& m = g.sessions;
    m.players[1].ai = true;
    std::vector<Simulation::Diplomacy::ActionValue> sent;
    m.broadcast_action = [&](const Simulation::Diplomacy::ActionValue& action, Id flags) {
        check(flags == 1 && action.flags == 1 && !action.alternate, "declaration action flags");
        sent.push_back(action);
    };
    const std::pair<Id, Id> cases[] = {
        {0xeabd49ad, War::surprise}, {0x91baad6d, War::formal}, {0xc7cc3e5a, War::holy},
        {0x919f99e7, War::reconquest}, {0x1b1a5925, War::liberation}, {0x1751f19f, War::protectorate},
        {0x88f8e160, War::colonial}, {0xe9c1ba7a, War::territorial}, {0x33b505c6, War::golden},
        {0xe23efec9, War::emergency}, {0x05a47df8, War::retribution}, {0x0701fca9, War::ideological},
        {0x42922e43, War::surprise}
    };
    for (const auto& [type, cause] : cases) {
        auto statement = GameCore::Diplomacy::Statement::DeclareWar::Create(type, 0, 1);
        statement.initiator = 0;
        statement.response = initial;
        check(IsValidStatementType(type) && statement.from == 0 && statement.to == 1 &&
              statement.session == UINT32_MAX, "declaration factory");
        GameCore::Diplomacy::Statement::DeclareWar::Process(statement, nullptr, m, g.world);
        check(Id(sent.back().parameter) == cause, "statement to war type");
    }
    sent.clear();
    m.valid = [](const GameCore::Diplomacy::Statement::Instance&) { return false; };
    check(m.RequestSession(0, 1, 0xeabd49ad), "request registered statement");
    m.ValidatePending(0);
    check(m.open.size() == 1, "declaration uses its own validity predicate");
    auto& session = m.open.front();
    check(m.ProcessStatement(session.pending.front()) && sent.size() == 1 &&
          !g.relations.IsAtWar(0, 1), "queued action awaits delivery");
    check(session.pending.size() == 1 && session.pending.front()->from == 1 &&
          session.pending.front()->response == 0 && session.pending.front()->subtype == 0xb6fa1284,
          "automatic recipient acknowledgement");
    m.ProcessAction(0, 1, GameCore::Messages::DiplomacyAction{sent.back()}.fields);
    check(g.relations.IsAtWar(0, 1), "serialized action reaches the treaty state");
    Int reported = 0;
    g.world.report_statement = [&](Id event, const Fields&) { if (event == 0xfc731e25) ++reported; };
    m.ProcessPending();
    check(sent.size() == 1 && reported == 1 && session.pending.empty(), "acknowledgement uses base process");
    auto reply = GameCore::Diplomacy::Statement::DeclareWar::Create(0xeabd49ad, 1, 0);
    reply.response = initial;
    reply.initiator = 1;
    GameCore::Diplomacy::Statement::DeclareWar::Process(reply, nullptr, m, g.world);
    check(reported == 2 && sent.size() == 1, "nonlocal initiator does not send action");
}

void PeaceFactories() {
    constexpr Id type = 0x19a71b70;
    const auto [key, create] = GameCore::Diplomacy::Statement::MakePeace::Register();
    check(key == type && IsValidStatementType(key) && create(13)->type == 13,
          "peace registration supplies the type-only factory");
    GameCore::Diplomacy::Statement::MakePeace proposal{type};
    check(proposal.from == -1 && proposal.to == -1 && proposal.session == UINT32_MAX &&
          !proposal.proposed_action && !proposal.second_action && proposal.response == 0,
          "empty base proposal");
    GameCore::Diplomacy::Statement::MakePeace participants{type, 4, 2};
    check(participants.GetInitiator() == 4 && participants.GetOtherPlayer(4) == 2 &&
          participants.GetOtherPlayer(2) == 4 && participants.GetOtherPlayer(3) == 4 &&
          participants.proposed_action.has_value(), "peace proposal assigns sender and resolves counterpart");
    participants.SetInitiator(2);
    check(participants.GetInitiator() == 2 && participants.from == 4, "initiator is independent");
    GameCore::Diplomacy::Statement::MakePeace blank{type};
    auto empty = GameCore::Diplomacy::Statement::MakePeace::Create(type);
    check(!blank.proposed_action && blank.initiator == -1 && !empty->proposed_action &&
          empty->type == type && !CreateStatement(key, 4, 2)->proposed_action,
          "type-only creation leaves action empty, even after generic player setters");
    GameCore::Diplomacy::Statement::MakePeace direct{type, 4, 2};
    auto peace = GameCore::Diplomacy::Statement::MakePeace::Create(4, 2);
    const auto action = GameCore::Diplomacy::Action::SetWarState::Create(4, 2, War::peace, false);
    check(direct.proposed_action == action && peace.proposed_action == action &&
          peace.session == UINT32_MAX && peace.initiator == 4 && !peace.second_action,
          "direct peace owns original directed action");
    GameCore::Diplomacy::Manager game;
    game.valid = [](const auto&) { return false; };
    check(GameCore::Diplomacy::Statement::ProposeAction::GetActionType(blank) == UINT32_MAX && GameCore::Diplomacy::Statement::ProposeAction::IsValid(blank, game) &&
          GameCore::Diplomacy::Statement::ProposeAction::GetActionType(peace) == GameCore::Diplomacy::Action::SetWarState::type && GameCore::Diplomacy::Statement::ProposeAction::IsValid(peace, game) &&
          !GameCore::Diplomacy::Statement::ProposeAction::ActionRequiresResponse(peace), "proposal validity delegates to its action");
    peace.response = initial;
    check(GameCore::Diplomacy::Statement::ProposeAction::ActionRequiresResponse(peace), "only the initial statement requires a reply");
    peace.proposed_action = Simulation::Diplomacy::ActionValue{4, 2, 0xc08d3473};
    check(!GameCore::Diplomacy::Statement::ProposeAction::IsValid(peace, game), "other action validity uses supplied predicate");
}

void PeaceVariants() {
    auto peace = GameCore::Diplomacy::Statement::MakePeace::Create(4, 2);
    peace.session = MakeID(4, 2);
    peace.response = initial;
    GameCore::Diplomacy::Session::Instance owner{4, 2};
    Fields fields;
    GameCore::Diplomacy::Statement::ProposeAction::ToVariants(peace, fields, &owner);
    const auto action = GameCore::Messages::DiplomacyAction{*peace.proposed_action}.fields;
    check(fields.size() == 14 && fields.back() == Fields::value_type{0x88916b23, action} &&
          CreateAction(action) == peace.proposed_action && !CreateAction(ActionFields{{0xecdf8382, 7u}}),
          "ordered embedded map after report metadata and registered action reconstruction");
    GameCore::Diplomacy::Statement::MakePeace copy{peace.type};
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(copy, fields);
    check(copy.proposed_action == peace.proposed_action && copy.session == peace.session &&
          copy.response == initial && !copy.second_action, "base proposal decodes primary action");
    const auto alternate = GameCore::Diplomacy::Action::SetWarState::Create(3, 1, 0, true);
    const auto second = GameCore::Messages::DiplomacyAction{alternate}.fields;
    const Id wars[]{War::formal};
    fields.push_back({0x5540a810, second});
    GameCore::Diplomacy::Statement::MakePeace::FromVariants(copy, fields, wars);
    check(copy.proposed_action == peace.proposed_action &&
          copy.second_action == GameCore::Diplomacy::Action::SetWarState::Create(3, 1, War::formal, true),
          "two distinct input keys and loaded war index");
    Fields duplicate;
    GameCore::Diplomacy::Statement::ProposeAction::ToVariants(copy, duplicate);
    auto decoded = CreateNoticeStatement(duplicate);
    check(duplicate.size() == 12 && decoded && decoded->proposed_action == copy.second_action &&
          !decoded->second_action, "native second write replaces the first under the same key");
    GameCore::Diplomacy::Statement::MakePeace::FromVariants(*decoded, {{0x88916b23, false}});
    check(decoded->proposed_action == copy.second_action, "wrong field type leaves action intact");
    GameCore::Diplomacy::Statement::MakePeace::FromVariants(*decoded, {{0x88916b23, ActionFields{}}});
    check(decoded->proposed_action == peace.proposed_action, "failed action creation triggers peace fallback");

    auto reply_owner = peace.MakeResponse(positive);
    auto& reply = *reply_owner;
    check(!reply.proposed_action && reply.from == 2 && reply.to == 4 && reply.initiator == 4,
          "base response builder reverses endpoints without copying the proposal");
    const auto payload = GameCore::Messages::DiplomacyStatement{reply}.fields;
    GameCore::Diplomacy::Statement::MakePeace::FromVariants(reply, payload);
    check(reply.proposed_action == peace.proposed_action && !GameCore::Diplomacy::Statement::ProposeAction::ActionRequiresResponse(reply),
          "reply decode rebuilds action in the initiator's direction");
    check(NoticeSender(payload) == 2 && NoticeSender({}) == -1 &&
          NoticeOtherPlayer(payload, 4) == 2 && NoticeOtherPlayer(payload, 2) == 4 &&
          NoticeOtherPlayer(payload, 5) == 4, "notification endpoints");
    Game g;
    auto& m = g.sessions;
    auto& player = m.players.at(2);
    GameCore::Reporting::Notification::PlayerNotifications records;
    records.records.push_back({.type=0xe661da67, .id=9});
    player.notifications = &records;
    player.notices[9] = {-1, UINT32_MAX};
    player.notice_statements[9] = payload;
    check(!m.HasPendingNotificationForAction(GameCore::Diplomacy::Deal::Item::Agreements::peace, 2, 4), "no reply blocker");
    player.notice_statements[9] = fields;
    check(m.HasPendingNotificationForAction(GameCore::Diplomacy::Deal::Item::Agreements::peace, 2, 4),
          "typed peace notification resolves its action from the original parameters");
    m.RemovePendingNotificationsForAction(GameCore::Diplomacy::Deal::Item::Agreements::peace, 4, 2);
    check(records.Find(9)->dismissed, "removal uses restored proposal metadata");
}

void PeaceResponses() {
    for (Int choice : {0, 1, 2}) {
        Game g;
        auto& m = g.sessions;
        m.players[1].ai = true;
        m.valid = [](const auto&) { return false; };
        auto proposal = GameCore::Diplomacy::Statement::MakePeace::Create(0, 1);
        check(m.RequestSession(proposal), "human to external controller");
        m.ValidatePending(0);
        check(m.HasOpenSession(0, 1), "pending proposal validates through its action");
        auto& session = m.open.front();
        proposal = dynamic_cast<GameCore::Diplomacy::Statement::MakePeace&>(*session.pending.front());
        session.pending.clear();
        std::vector<Simulation::Diplomacy::ActionValue> sent;
        m.broadcast_action = [&](Simulation::Diplomacy::ActionValue action, Id flags) {
            check(flags == 1 && session.pending.empty(), "action before positive reply");
            sent.push_back(action);
        };
        g.world.peace_response = [&](const Simulation::Diplomacy::ActionValue& a, Int sender) {
            check(sender == 0 && a == proposal.proposed_action, "external choice receives the proposal");
            return choice;
        };
        GameCore::Diplomacy::Statement::ProposeAction::Process(proposal, &session, m, g.world);
        check(session.pending.size() == 1 && session.pending.front()->from == 1 &&
              session.pending.front()->response == (choice == 1 ? positive : 0x164480cd) &&
              session.pending.front()->subtype == (choice == 1 ? 0x988a4fb4 : 0x6dce22fe) &&
              !session.pending.front()->proposed_action && sent.size() == Id(choice == 1) &&
              proposal.proposed_action.has_value() == (choice != 1), "only one accepts and transfers ownership");
    }
    for (Id reply : {positive, 0x164480cdu, 0x8fb405fdu}) {
        Game g;
        auto& m = g.sessions;
        m.players[1].ai = true;
        auto& session = m.open.emplace_back(GameCore::Diplomacy::Session::Instance{1, 0});
        auto s = GameCore::Diplomacy::Statement::MakePeace::Create(0, 1);
        s.initiator = 1;
        s.session = session.id;
        s.response = reply;
        s.proposed_action = GameCore::Diplomacy::Action::SetWarState::Create(1, 0, War::peace, false);
        Int count = 0;
        m.broadcast_action = [&](Simulation::Diplomacy::ActionValue a, Id flags) {
            check(a.from == 1 && a.to == 0 && flags == 3 &&
                  session.pending.size() == Id(reply != positive),
                  "external initiator receives acknowledgement before rejection send, after acceptance send");
            ++count;
        };
        GameCore::Diplomacy::Statement::ProposeAction::Process(s, &session, m, g.world);
        check(count == 1 && !s.proposed_action && session.pending.size() == 1 &&
              session.pending.front()->response == reply &&
              session.pending.front()->subtype == (reply == positive ? 0xc20ef7ff : 0x374a9ab5),
              "both negative replies also send the primary action for a nonhuman initiator");
    }

    Game g;
    auto& m = g.sessions;
    auto& session = m.open.emplace_back(GameCore::Diplomacy::Session::Instance{0, 1});
    auto s = GameCore::Diplomacy::Statement::MakePeace::Create(1, 0);
    s.session = session.id;
    s.response = positive;
    Int closes = 0, reports = 0;
    m.broadcast_command = [&](Id id, Id command, Int actor) {
        check(id == session.id && command == close_command && actor == 0, "local close command");
        ++closes;
    };
    g.world.report_statement = [&](Id, const Fields&) { ++reports; };
    m.broadcast_action = [](Simulation::Diplomacy::ActionValue, Id) { throw std::runtime_error("unexpected action"); };
    GameCore::Diplomacy::Statement::ProposeAction::Process(s, &session, m, g.world);
    s.initiator = 0;
    GameCore::Diplomacy::Statement::ProposeAction::Process(s, &session, m, g.world);
    s.response = 99;
    GameCore::Diplomacy::Statement::ProposeAction::Process(s, &session, m, g.world);
    m.players[1].ai = true;
    s.response = positive;
    GameCore::Diplomacy::Statement::ProposeAction::Process(s, &session, m, g.world);
    check(closes == 2 && reports == 2 && s.proposed_action, "initiator and remote human close, others report");
}

void Actions() {
    Game g;
    auto& m = g.sessions;
    auto peace = CreateAction(GameCore::Diplomacy::Action::SetWarState::type).value();
    check(peace.parameter == -1 && !peace.alternate && peace.from == -1 && peace.to == -1 &&
          GameCore::Diplomacy::Action::SetWarState::IsValid() && GameCore::Diplomacy::Action::SetWarState::ShowUI(peace), "default action");
    auto a = GameCore::Diplomacy::Action::SetWarState::Create(0, 1, War::holy, true);
    std::vector<Id> keys;
    check(!GameCore::Diplomacy::Action::SetWarState::TestProcess(a, nullptr) && GameCore::Diplomacy::Action::SetWarState::TestProcess(peace, &keys) &&
          keys.empty() && GameCore::Diplomacy::Action::SetWarState::TestProcess(a, &keys) &&
          keys == std::vector<Id>{0x9e3cae9f, 0x90d3d457}, "war test requires output, peace has no keys");
    GameCore::Diplomacy::Action::SetWarState::Process(GameCore::Diplomacy::Action::SetWarState::Create(0, 0, War::surprise, false), m, g.world);
    GameCore::Diplomacy::Action::SetWarState::Process(GameCore::Diplomacy::Action::SetWarState::Create(0, 1, War::holy, false), m, g.world);
    check(m.open.empty() && !g.relations.IsAtWar(0, 1), "same actor and rejected cause");
    GameCore::Diplomacy::Action::SetWarState::Process(a, m, g.world);
    check(g.relations.IsAtWar(0, 1) && m.open.front().pending.front()->type == 0x64022fc2,
          "joint bypass and joint human notice");
    m.open.clear();
    peace.from = 0;
    peace.to = 1;
    GameCore::Diplomacy::Action::SetWarState::Process(peace, m, g.world);
    check(g.relations.IsAtWar(0, 1) && m.open.front().pending.front()->type == 0x19a71b70,
          "human peace proposal deferred");
    peace.flags = 1;
    GameCore::Diplomacy::Action::SetWarState::Process(peace, m, g.world);
    check(!GameCore::Diplomacy::Action::SetWarState::ShowUI(peace) && g.relations.IsAtWar(0, 1), "peace refused during minimum");
    g.context.turn += 10;
    m.players[0].ai = m.players[1].ai = true;
    Int answer = 2, result = -1;
    g.world.peace_response = [&](const Simulation::Diplomacy::ActionValue& action, Int sender) {
        check(sender == 0 && action == peace, "external decision arguments");
        return answer;
    };
    g.world.peace_result = [&](const Simulation::Diplomacy::ActionValue&, Int other, Int reply) {
        check(other == 1, "response target");
        result = reply;
    };
    GameCore::Diplomacy::Action::SetWarState::Process(peace, m, g.world);
    check(result == 2 && g.relations.IsAtWar(0, 1), "peace rejected externally");
    answer = 1;
    GameCore::Diplomacy::Action::SetWarState::Process(peace, m, g.world);
    check(result == 1 && !g.relations.IsAtWar(0, 1), "accepted peace applied");
    m.open.clear();
    m.players[0].ai = m.players[1].ai = false;
    GameCore::Diplomacy::Action::SetWarState::Process(a, m, g.world);
    check(!g.relations.IsAtWar(0, 1) && m.open.empty(), "joint action still checks peace duration");
    g.context.turn += 10;
    g.terms.send_war_action(0, 1, War::surprise, true);
    check(!g.relations.IsAtWar(0, 1), "human action waits for delivery");
    m.players[0].ai = true;
    g.terms.send_war_action(0, 1, War::surprise, true);
    check(g.relations.IsAtWar(0, 1) && m.open.front().pending.front()->type == 0xeabd49ad,
          "treaty action dispatch");
}

void Legality() {
    Game g;
    auto& w = g.world;
    auto& p = g.p[0];
    auto& r = g.relations;
    WarFailure failure{};
    auto can = [&](Id type, Int delay = -1) {
        return p.CanDeclareWarOn(1, type, false, false, delay, w, &failure);
    };
    for (Id type : {War::joint, War::peace, War::surprise, War::suzerain, War::pact, War::emergency})
        check(!WarTypeNeedsDenouncement(type), "exempt causes");
    check(WarTypeNeedsDenouncement(War::formal) && WarTypeNeedsDenouncement(42), "default denouncement");
    check(!p.CanDeclareWarOn(0, War::surprise, false, false, -1, w) &&
          !p.CanDeclareWarOn(-1, War::surprise, false, false, -1, w), "invalid and self");
    w.earliest_major_turn = 21;
    check(!can(War::surprise) && failure.reason == Reason::earliest, "earliest major turn");
    g.context.players.at(1).major = false;
    check(!can(War::surprise), "minor action missing");
    w.minor_action_index = 0;
    check(can(War::surprise), "minor ignores earliest major turn");
    g.context.players.at(1).major = true;
    g.context.turn = 21;
    check(!can(War::formal) && failure.reason == Reason::denounce, "no declaration without denouncing");
    p.denounced_turn[1] = 15;
    r.speed.cost_percent = 200;
    check(!can(War::formal) && failure.reason == Reason::delay && failure.remaining == 4,
          "global denouncement delay scaled");
    constexpr Id formal = 0x1379da9e;
    w.rules[formal] = {1, 6};
    check(can(War::formal) && !can(War::formal, 7) && failure.remaining == 1,
          "unscaled definition and explicit override");
    p.ResetDenouncement(1);
    g.p[1].denounced_turn[0] = 21;
    check(p.HasBeenDenouncedBy(1, r) && can(War::formal), "reverse denouncement immediate");
    r.SetIsInDefensivePact(0, 1, true, 21);
    check(p.HasDefensivePact(1, r) && !can(War::formal) && failure.reason == Reason::pact, "pact");
    r.SetIsInDefensivePact(0, 1, false, 21);
    auto& actor = g.p[0];
    actor.EditBans() = {-1, 1};
    check(actor.GetBannedDiploActions(formal, w) && !actor.GetBannedDiploActions(9, w) &&
          !can(War::formal) && !can(War::joint), "joint and formal share a ban");
    actor.EditBans()[1] = -1;
    actor.EditCivilizationBans() = {{1, 5}};
    check(actor.GetBannedDiploActionsSpecificCivilizations(formal, 5, w) &&
          !actor.GetBannedDiploActionsSpecificCivilizations(formal, -1, w) && can(War::formal),
          "civilization definition resolution");
    w.players[1].civilization = 5;
    check(!can(War::formal), "civilization ban");
    r.pairs.at(r.index(0, 1)).war_turn = 2;
    check(!can(War::surprise) && failure.reason == Reason::peace && failure.remaining == 1,
          "scaled minimum peace length");
    ++g.context.turn;
    check(can(War::surprise) && !can(0x42) && failure.reason == Reason::cause, "inclusive peace cutoff");
}

void Causes() {
    Game g;
    auto& w = g.world;
    auto& actor = w.players[0];
    auto& target = w.players[1];
    const auto can = [&](Id type) { return g.p[0].CanDeclareWarOn(1, type, true, false, -1, w); };
    for (Id type : {War::holy, War::reconquest, War::liberation, War::protectorate, War::colonial,
                    War::territorial, War::golden, War::retribution, War::ideological, War::suzerain})
        check(!can(type), "missing cause rejected");
    g.p[0].EditConvertedCities()[1] = true;
    GameCore::AI::Diplomatic occupation;
    g.relations.sources[1].occupation = &occupation;
    occupation.SetOccupyingOriginalCity(0, true);
    occupation.SetOccupyingOriginalCity(3, true);
    g.p[0].alive_majors = {0, 1, 3};
    check(!w.IsOccupyingOriginalFriendCity(1, 0), "no occupied friend");
    g.relations.SetHasDeclaredFriendship(0, 3, true, 1);
    check(g.p[0].HasCityConvertedBy(1) && w.IsOccupyingOriginalFriendCity(1, 0) &&
          can(War::holy) && can(War::reconquest) && can(War::liberation), "occupied friend and own cities");
    w.rules[0x79083542] = {0, -1, 2};
    actor.chronology = 4;
    target.chronology = 2;
    check(actor.GetEraLeadOver(target) == 2 && can(War::colonial), "colonial lead inclusive");
    target.chronology = 3;
    check(!can(War::colonial), "colonial insufficient lead");
    actor.government = 12;
    target.government = 13;
    w.tier_three = {12, 13};
    check(can(War::ideological), "distinct tier three governments");
    target.government = 12;
    check(!can(War::ideological), "identical governments");
    w.rules[0x01d50f1c] = {0, -1, 0, 5};
    check(g.p[0].blackboard.GetBrokenPromiseTurn(1) == -1, "unset promise");
    g.p[0].blackboard.broken_promises[1] = 16;
    check(g.p[0].blackboard.GetBrokenPromiseTurn(1) == 16 && can(War::retribution), "broken promise in window");
    ++g.context.turn;
    check(!can(War::retribution), "duration exclusive");
    g.context.players.at(2).suzerain = 0;
    w.alive_minors = {2};
    g.terms.SetAtWar(g.context, 1, 2, Int(War::surprise));
    check(g.p[0].IsWarOnAlliedCityState(1, w) && can(War::protectorate), "protected minor at war");
    g.context.players.at(0).suzerain = 2;
    g.relations.pairs.at(g.relations.index(0, 1)).war_turn = g.context.turn;
    check(can(War::suzerain), "suzerain war zeroes peace duration");
    g.terms.SetAtWar(g.context, 0, 1, Int(War::surprise));
    check(can(War::suzerain) && !can(War::surprise), "suzerain war can replace existing war");
    target.free_cities = true;
    check(!can(War::suzerain), "suzerain war excludes Free Cities");
}

void Teams() {
    Game g;
    auto& actor = g.p[0];
    auto& r = g.relations;
    auto& w = g.world;
    auto& players = g.context.players;
    r.SetHasDeclaredFriendship(0, 1, true, 9);
    check(actor.AreTeamsFriendly(1, w) && !actor.AreTeamsFriendly(-1, w), "direct or missing player");
    r.SetHasDeclaredFriendship(0, 1, false, 10);
    std::vector<std::pair<Int, Int>> order;
    w.declared = [&](Int a, Int b, Id type, bool joint) {
        check(type == War::formal && joint, "team member arguments");
        order.emplace_back(a, b);
    };
    actor.DeclareWarOn(-1, War::formal, true, true, true, w);
    actor.DeclareWarOn(1, War::formal, false, true, true, w);
    check(order.empty(), "unteamed individual rechecks denouncement");
    players.at(0).team = players.at(2).team = 7;
    players.at(1).team = players.at(3).team = 9;
    check(!actor.CanDeclareWarOn(2, War::surprise, false, false, -1, w), "same team");
    r.SetPermanentAlliance(2, 3, 11);
    r.SetHasDeclaredFriendship(2, 3, false, 11);
    check(actor.AreTeamsFriendly(1, w), "permanent alliance between teammates");
    actor.DeclareWarOn(1, War::formal, false, true, true, w);
    check(order.empty(), "team alliance blocks declaration");
    r.permanent[r.index(2, 3)] = false;
    r.alliance_types[r.index(2, 3)] = 2;
    check(actor.AreTeamsFriendly(1, w), "temporary alliance between teammates");
    r.alliance_types[r.index(2, 3)] = -1;
    actor.DeclareWarOn(1, War::formal, false, true, true, w);
    check(order == std::vector<std::pair<Int, Int>>{{2, 3}, {2, 1}, {0, 3}, {0, 1}} &&
          !r.IsAtWar(0, 4), "living roster order, forced individual declarations");
}

void Individual() {
    Game g;
    auto& w = g.world;
    auto& r = g.relations;
    auto& p = g.p[0];
    auto& q = g.p[1];
    p.SetHasDelegationAt(1, true, w);
    q.SetHasEmbassyAt(0, true, w);
    check(p.HasDelegationAt(1) && q.HasEmbassyAt(0), "bilateral mission state");
    r.SetHasMet(2, 0, 1);
    r.SetHasMet(2, 1, 1);
    r.SetHasMet(3, 1, 1);
    std::vector<Int> order;
    g.terms.expel = [&](Int a, Int, Int reason) { check(reason == 3, "expel reason"); order.push_back(a); };
    w.delegation = [&](Int a, Int b, bool value) {
        check(!value && !g.p[a].HasDelegationAt(b) && r.IsAtWar(a, b), "delegation after write");
        order.push_back(10 + a);
    };
    w.embassy = [&](Int a, Int b, bool value) {
        check(!value && !g.p[a].HasEmbassyAt(b), "embassy after write");
        order.push_back(20 + a);
    };
    r.effects.recheck_visibility = [&](Int a, Int) { order.push_back(30 + a); };
    g.terms.can_receive_influence = [](Int target) { return target == 1; };
    w.block_influence = [&](Int target, Int sender) {
        check(target == 1 && sender == 0, "influence direction");
        order.push_back(40);
    };
    w.declared = [&](Int a, Int b, Id type, bool joint) {
        check(a == 0 && b == 1 && type == War::formal && !joint, "signal payload");
        order.push_back(50);
    };
    w.notify = [&](Id type, Int recipient, Int a, Int b) {
        check(type == 0x2e66c50c && a == 0 && b == 1, "major notification");
        order.push_back(60 + recipient);
    };
    r.effects.report = [&](Id type, Int a, Int b, Int) {
        check(type == 0x7dddaff1 && a == 0 && b == 1, "war report");
        order.push_back(70);
    };
    p.IndividualDeclareWarOn(1, War::formal, false, false, w);
    check(order.empty() && !r.HasMet(0, 1) && p.HasDelegationAt(1), "rejection before effects");
    p.denounced_turn[1] = 1;
    p.IndividualDeclareWarOn(1, War::formal, false, false, w);
    check(order == std::vector<Int>{0,1,10,11,20,21,30,31,40,50,62,60,61,70} &&
          r.HasMet(0, 1) && !p.HasDenounced(1) && r.StartedWarWith(0, 1),
          "ordered writes, unchanged mission signals, contacts, notifications and report");
}

void BoundManagers() {
    Game g;
    Simulation::Test::ConstructionFixture f;
    GameCore::Game::GreatPeople people;
    Simulation::Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    auto& w = g.world;
    w.eras = &eras;
    w.golden_commemoration = 7;
    w.map = &f.map;
    w.adjacent_range = 2;
    g.relations.sources[0].cities = &f.cities.players[0];
    g.relations.sources[1].cities = &f.cities.players[1];
    auto add_city = [&](Int owner, Id id, Simulation::PlotCoord location) {
        auto& entry = f.cities.players[owner].cities.try_emplace(id, Simulation::WorkerCityID{owner, id},
            f.grants.State(owner).religion).first->second;
        entry.identity.location = location;
    };
    add_city(1, 4, {6, 6});
    add_city(1, 5, {7, 6});
    check(!w.AreAdjacentEmpires(0, 1) && w.AreAdjacentEmpires(1, 0), "count each source city once");
    add_city(0, 9, {9, 6});
    check(w.AreAdjacentEmpires(0, 1) && g.p[0].CanDeclareWarOn(1, War::territorial, true, false, -1, w),
          "territorial war includes cities exactly in range");
    eras.golden = {true};
    eras.choices.resize(1);
    check(!g.p[0].CanDeclareWarOn(1, War::golden, true, false, -1, w), "missing commemoration");
    eras.choices[0].vActiveCommemorations = {GameCore::CommemorationTypes(7)};
    check(w.HasGoldenAgeWithCommemorationType(0, 7) &&
          g.p[0].CanDeclareWarOn(1, War::golden, true, false, -1, w), "active golden commemoration");
    Simulation::Influence::EnvoyOrders envoys{g.relations};
    GameCore::Player::Influence influence[2];
    Simulation::DismissalCommands::Player levy[2];
    for (Int i : {0, 1}) {
        levy[i].level = Simulation::Influence::CivilizationLevel{i == 0, i == 1};
        envoys.players.emplace(i, Simulation::Influence::EnvoyPlayer{influence[i], levy[i],
            i ? Simulation::Influence::Kind::minor : Simulation::Influence::Kind::major});
    }
    envoys.alive = {0, 1};
    w.envoys = &envoys;
    g.context.players.at(1).major = false;
    w.minor_action_index = 1;
    GameCore::Player::CulturalIdentity owners[]{{0}, {1}};
    Simulation::Identity::Context context{.map=&f.map, .alive=owners};
    Simulation::Governors::Rules rules;
    Simulation::City city{1, 0};
    GameCore::City::CulturalIdentity foreign{city, 1, {3, 3}};
    Simulation::Governors::Site cities[]{{12, foreign}};
    GameCore::Player::Governors governors{owners[0], context, rules, cities};
    auto& governor = governors.instances[0];
    governor.owner = 0;
    governor.assigned = {1, 12};
    w.players[0].governors = &governors;
    w.Bind(g.sessions);
    Int notices = 0;
    w.notify = [&](Id type, Int, Int, Int) { check(type == 0xb3eff359, "minor notice"); ++notices; };
    envoys.declare_war(0, 1, War::surprise, false, false, false);
    check(governor.assigned == Simulation::Governors::unassigned &&
          envoys.players.at(1).blocked_from[0] && notices == 2, "governor and envoy bindings");
    envoys.make_peace(0, 1, true);
    check(!g.relations.IsAtWar(0, 1) && !envoys.players.at(1).blocked_from[0], "envoy peace binding");
}

void ArchivedSurprise() {
    // Both linux-small-declare-war result files record the same scalar outcomes.
    Game g;
    Simulation::Test::ConstructionFixture f;
    Simulation::Contact::Manager contacts{f.game, g.relations, g.sessions, 6};
    f.config.slots[0].level = f.config.slots[1].level = Simulation::Initialization::major;
    f.processor.players[0].alive = f.processor.players[1].alive = true;
    f.processor.turn = 1;
    g.world.contacts = &contacts;
    g.world.Bind(g.sessions);
    g.context.turn = 1;
    g.world.earliest_major_turn = 0;
    contacts.Meet(0, 1, nullptr, {});
    check(g.relations.HasMet(0, 1), "archived contact setup");
    f.gameplay.seed = 0xb3d48262;
    f.gameplay.calls = 601;
    f.gameplay.resets = 0;
    f.gameplay.sync = 1;
    auto& p = g.p[0];
    check(p.CanDeclareWarOn(1, 0x4396d725, false, false, -1, g.world), "archived legal before");
    p.DeclareWarOn(1, 0x4396d725, false, false, false, g.world);
    check(!p.CanDeclareWarOn(1, 0x4396d725, false, false, -1, g.world) &&
          g.relations.IsAtWar(0, 1) && g.relations.IsAtWar(1, 0) && p.at_war[1] && g.p[1].at_war[0],
          "archived bilateral war and second legality query");
    check(f.gameplay.seed == 0xb3d48262 && f.gameplay.calls == 601 &&
          f.gameplay.resets == 0 && f.gameplay.sync == 1, "gameplay RNG unchanged");
}
} // namespace

int main() {
    try {
        JointWarTypes();
        WarmongerPoints();
        CombatBindings();
        Statements();
        PeaceFactories();
        PeaceVariants();
        PeaceResponses();
        Actions();
        Legality();
        Causes();
        Teams();
        Individual();
        BoundManagers();
        ArchivedSurprise();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2919040 DeclareWar::GetNotificationText

// XP2 test 0x291b510 MakePeace::GetNotificationText
