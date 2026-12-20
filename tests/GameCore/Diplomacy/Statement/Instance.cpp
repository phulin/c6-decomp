#include "Data/TypedVariant.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/MeetingEffects.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Messages/Factory.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

#include "GameCore/Messages/DiplomacyDeal.hpp"

#include <iostream>
#include <iterator>
#include <stdexcept>

namespace {
using namespace Simulation::Diplomacy;
using Simulation::Messages::Encode;
using Simulation::PlotCoord;
constexpr Id neutral = 0xd69a0de2, exchange = 0xd6b6fe21, response = 0x07b76848;
constexpr Id delegation = 0xc08d3473;

void Check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

std::string Words(std::initializer_list<Id> words) {
    std::string bytes;
    for (Id word : words)
        for (int i = 0; i < 32; i += 8) bytes += char(word >> i);
    return bytes;
}

template<class T>
void Body(T& decoded, const T& source, const std::string& bytes) {
    std::ostringstream out;
    source.PutInBufferBody(out);
    Check(out.str() == bytes && Encode(source) == Words({T::type}) + bytes, "encoded body");
    std::istringstream in(bytes);
    decoded.SetFromBufferBody(in);
    Check(in.peek() == EOF && Encode(decoded) == Encode(source), "complete body read");
}

void TestStreams() {
    GameCore::Messages::DiplomacyStatement statement;
    auto first = Simulation::Test::CreateMessage(GameCore::Messages::DiplomacyStatement{});
    Check(statement.fields.empty() && !first->GetUnreadiesTurn() &&
          std::string_view(first->GetInstanceName()) == "DiplomacyStatement", "statement prototype");
    Fields fields{{9, -1}, {3, 0xf1234567u}, {1, PlotCoord{5, -7}}};
    statement.Init(3, 1, fields);
    fields.clear();
    Body(*first, statement, Words({3, 1, 3, 9, 2, 0, 0, UINT32_MAX, 3, 3, 0, 0, 0xf1234567,
                                 1, 13, 0x01000001, 8, 5, Id(-7)}));
    Check(Encode(GameCore::Messages::DiplomacyStatement{3, 1, first->fields}) == Encode(statement), "copy fields");
    const ActionFields nested{{7, true}, {2, -1}};
    Body(*first, GameCore::Messages::DiplomacyStatement{3, 1, {{0x88916b23, nested}}},
         Words({3, 1, 1, 0x88916b23, 10, 0x05000000, 0, 2, 2, 2, 0, 0, UINT32_MAX, 7, 1, 0, 0, 1}));
    GameCore::Diplomacy::Statement::FirstMeeting meeting{0, 1, neutral};
    meeting.hospitality_city = {3, 4};
    statement.Init(meeting);
    Check(statement.fields.size() == 15 && statement.from == 0 && statement.to == 1 &&
          GameCore::Messages::DiplomacyStatement(meeting).fields.size() == 12, "instance initialization upserts");
    GameCore::Messages::DiplomacyAction action;
    auto second = Simulation::Test::CreateMessage(GameCore::Messages::DiplomacyAction{});
    Check(action.fields.empty() && second->GetUnreadiesTurn() &&
          std::string_view(second->GetInstanceName()) == "DiplomacyAction", "action prototype");
    ActionFields map{{9, true}, {3, Fields{{77, Id(42)}}}};
    action.Init(1, 2, map);
    Body(*second, action, Words({1, 2, 2, 3, 22, 0x41000000, 0, 1, 77, 3, 0, 0, 42,
                                 9, 1, 0, 0, 1}));
    Check(Encode(GameCore::Messages::DiplomacyAction{1, 2, map}) == Encode(action), "ordered action map");
    const auto result = Simulation::Diplomacy::ActionValue::CreateResult(meeting);
    action.Init(result);
    Check(action.fields.size() == 10 && action.from == 0 && action.to == 1 &&
          GameCore::Messages::DiplomacyAction(result).fields.size() == 8, "action instance initialization");

    GameCore::Messages::DiplomacySession session;
    auto third = Simulation::Test::CreateMessage(GameCore::Messages::DiplomacySession{});
    Check(session.actor == -1 && session.command == 0x3dc84696 && !third->GetUnreadiesTurn() &&
          std::string_view(third->GetInstanceName()) == "DiplomacySession", "session prototype");
    Body(*third, GameCore::Messages::DiplomacySession{7}, Words({7, 0x3dc84696, UINT32_MAX, 0, 0}));
    session.Init(2, close_command, 0);
    Check(Encode(session) == Encode(GameCore::Messages::DiplomacySession{2, close_command, 0}), "explicit command");
    session.parameters = {{8, false}};
    session.statement = {{7, 1}};
    Body(*third, session, Words({2, close_command, 0, 1, 8, 1, 0, 0, 0, 1, 7, 2, 0, 0, 1}));
    third->Init(restore_command, meeting);
    Check(third->actor == 0 && third->id == 1 && third->statement.size() == 13 &&
          third->parameters.size() == 1 && GameCore::Messages::DiplomacySession(restore_command, meeting).statement.size() == 12,
          "restore fills second map");
    for (auto bytes : {Words({3, 4, 1, 9, 2}), Words({3, 4, UINT32_MAX}),
                       Words({3, 4, 1, 9, 6, 0, 0, 1})}) {
        std::istringstream in(bytes);
        try {
            statement.SetFromBufferBody(in);
        } catch (const std::runtime_error&) { continue; }
        throw std::runtime_error("accepted short or unsupported variant");
    }
}

void TestStatementFields() {
    Check(IsValidStatementType(neutral) && IsValidStatementType(response) &&
          !IsValidStatementType(5) && !CreateStatement(5) && !CreateStatement(5, 2, 1), "statement registry");
    Check(CreateStatement(neutral)->session == UINT32_MAX, "unset session");
    auto s_owner = CreateStatement(neutral, 1, 0);
    auto& s = *s_owner;
    s.session = 1;
    s.hospitality_city = {4, 5};
    s.from_mood = 20;
    s.to_mood = 21;
    s.initiator = 1;
    s.response = initial;
    s.ai_state = 4;
    s.reason = 23;
    Fields fields;
    s.ToVariants(fields);
    Check(fields == Fields{{0xbaef29be, neutral}, {0x1226a98f, 0xb6fa1284u}, {0x381588cb, 1},
                          {0x9c594aff, 1}, {0x18383f56, 0}, {0x7f30e862, 1u}, {0xb387e941, 20u},
                          {0x47ed08aa, 21u}, {0x9bba1fc1, initial}, {0xec12c74a, 4u},
                          {0xaa26a82a, 23u}}, "base statement order, types and values");
    GameCore::Diplomacy::Statement::FirstMeeting copy{5, 6, 1};
    copy.FromVariants(fields);
    copy.FromVariants({{0x1226a98f, 42u}});
    Check(copy.type == neutral && copy.from == 1 && copy.to == 0 && copy.session == 1 &&
          copy.subtype == 42 && copy.reason == 23 && copy.ai_state == 4, "sparse overlay");
    GameCore::Diplomacy::Session::Instance session{1, 0};
    session.history = {GameCore::Diplomacy::Statement::Response{1, 0, 404}, s, GameCore::Diplomacy::Statement::Response{0, 1, 77}};
    Check(session.GetResponseStatement(0)->type == neutral && !session.GetResponseStatement(4) &&
          session.GetStatementCount(0, outgoing) == 1 && session.GetStatementCount(0, incoming) == 2 &&
          session.GetStatementCount(42, either) == 3, "response search and count");
    s.MeetingToVariants(fields, &session);
    Check(fields.size() == 14 && !std::get<bool>(fields[11].second) &&
          std::get<Id>(fields[12].second) == 3 && fields[13].first == 0xa005ae08, "report fields");
    copy.MeetingFromVariants(fields);
    Check(copy.hospitality_city == PlotCoord{4, 5}, "meeting coordinate");
    auto reply_owner = s.MakeResponse(positive);
    auto& reply = *reply_owner;
    Check(reply.type == neutral && reply.from == 0 && reply.to == 1 && reply.initiator == 1 &&
          reply.response == positive && reply.subtype == s.subtype && reply.from_mood == 21 &&
          reply.to_mood == 20 && reply.ai_state == -1 && reply.hospitality_city == s.hospitality_city,
          "reverse endpoints and moods, preserve city");
    Check(s.MakeResponse(1, 12)->subtype == 12 && s.MeetingResponse(3, 9, {})->response == 3 &&
          s.MakeResponse(7, 2, std::make_unique<GameCore::Diplomacy::Statement::Response>(0, 0, 17))->type == 17, "response overloads");
    GameCore::Diplomacy::Statement::Response plain{0, 1, response};
    Check(plain.MakeResponse(12)->to == 0 && plain.MakeResponse(13, 99)->subtype == 99,
          "base response");
}

template<class Proposal>
void TestProposal(Id type, Id action_type, const Simulation::Diplomacy::ActionValue& action) {
    StatementRegistry registry;
    Proposal::Register(registry);
    Check(registry.size() == 1 && registry.at(type)(17)->type == 17, "registered factory takes type");
    const Proposal blank{type};
    const auto factory = Proposal::Create(type);
    Check(!blank.proposed_action && !blank.second_action && blank.session == UINT32_MAX &&
          factory->type == type && factory->from == -1 && !factory->proposed_action, "empty proposal");
    const Proposal direct{type, 2, 1};
    const auto s = Proposal::Create(2, 1);
    Check(action.type == action_type && action.from == 2 && action.to == 1 && action.enabled &&
          !action.alternate && direct.proposed_action == action && s.proposed_action == action &&
          !s.second_action && s.type == type && s.initiator == 2 && s.session == UINT32_MAX,
          "participant factory owns a fresh action");
    auto other_owner = CreateStatement(type, 2, 1);
    auto& other = *other_owner;
    Check(!other.proposed_action && other.initiator == -1, "generic setters do not create an action");
    auto payload = GameCore::Messages::DiplomacyStatement{s}.fields;
    Check(payload.size() == 12 && payload.back().first == 0x88916b23 &&
          CreateNoticeStatement(payload)->proposed_action == action, "nested action round trip");
    Simulation::Diplomacy::ActionValue override{1, 2, delegation};
    payload.back().second = GameCore::Messages::DiplomacyAction{override}.fields;
    Proposal::FromVariants(other, payload);
    Check(other.proposed_action == override, "embedded primary wins over reconstruction");
    for (Id reply : {positive, 0x164480cdu, 0x8fb405fdu}) {
        auto response_owner = s.MakeResponse(reply);
        auto& response = *response_owner;
        auto fields = GameCore::Messages::DiplomacyStatement{response}.fields;
        Check(!response.proposed_action && fields.size() == 11, "reply starts empty");
        Proposal::FromVariants(response, fields);
        auto expected = action;
        if (type == 0xc0b4a8bf) {
            expected.enabled = reply != 0x164480cd;
            expected.alternate = reply == 0x8fb405fd;
        }
        Check(response.proposed_action == expected && CreateNoticeStatement(fields)->proposed_action == expected,
              "reply rebuilds action in the original direction");
    }
}

namespace Action = GameCore::Diplomacy::Action;
namespace Statement = GameCore::Diplomacy::Statement;

template<class T>
void TestToggleLifetime(Id key) {
    auto create = StockMessages().actions.at(key);
    auto first = create(static_cast<Action::Types::Type>(0xfedcba98));
    auto second = create(static_cast<Action::Types::Type>(key));
    auto* typed = dynamic_cast<T*>(first.get());
    Check(typed && first->GetType() == 0xfedcba98 && first->GetSubType() == UINT32_MAX &&
          first->GetFromPlayer() == -1 && first->GetToPlayer() == -1 && !first->GetFlags() &&
          !typed->m_bState && first->GetAiState() == AiStateInformation{}, "registered action type and defaults");
    typed->m_bState = true;
    if constexpr (std::is_same_v<T, Action::SetFriend>) {
        Check(!typed->m_bStopAsking, "friendship starts without a refusal");
        typed->m_bStopAsking = true;
    }
    first->SetFromPlayer(11);
    first->SetToPlayer(4);
    first->SetAiState({2, 3, 5});
    auto saved = first->Snapshot();
    first.reset();
    Check(saved.enabled && saved.alternate == std::is_same_v<T, Action::SetFriend> &&
          saved.GetAiState() == AiStateInformation{2, 3, 5} && saved.from == 11 && saved.to == 4 &&
          !second->Snapshot().enabled && second->GetType() == key, "independent factory owners and copied payload");
}

template<class T>
void TestStatementLifetime(Id key) {
    auto owner = CreateStatement(key);
    Check(dynamic_cast<T*>(owner.get()) && owner->GetType() == key, "statement registration preserves dynamic type");
    owner->ReadFields({{0x9c594aff, 3}, {0x18383f56, 8}, {0x381588cb, 3}}, {});
    Check(owner->from == 3 && owner->to == 8, "statement fields dispatch through base");
    if constexpr (std::is_base_of_v<Statement::ProposeAction, T>) {
        Check(owner->proposed_action && owner->proposed_action->from == 3 &&
              owner->proposed_action->to == 8, "proposal reconstructs directed action");
        owner->second_action = Action::StatementResult::Create(Fields{{1, 7}});
    }
    StatementOwner retained{*owner};
    Check(dynamic_cast<T*>(&*retained), "session retains the registered class");
    owner.reset();
    if constexpr (std::is_base_of_v<Statement::ProposeAction, T>) {
        Check(retained->second_action->result == Fields{{1, 7}} && retained->proposed_action->from == 3,
              "both owned slots survive in the queue copy");
    }
}

void TestDiplomacyLifetimes() {
    static_assert(std::has_virtual_destructor_v<Action::Instance>);
    static_assert(std::has_virtual_destructor_v<Statement::Instance>);
    TestToggleLifetime<Action::SetFriend>(Action::SetFriend::action_type);
    TestToggleLifetime<Action::SetDelegation>(Action::SetDelegation::action_type);
    TestToggleLifetime<Action::SetEmbassy>(Action::SetEmbassy::action_type);
    TestToggleLifetime<Action::SetAllied>(Action::SetAllied::action_type);
    TestToggleLifetime<Action::SetOpenBorders>(Action::SetOpenBorders::action_type);
    TestToggleLifetime<Action::RenewAlliance>(Action::RenewAlliance::action_type);
    TestToggleLifetime<Action::SetDenounced>(Statement::Denounce::statement_type);
    auto war = Action::SetWarState::Create(static_cast<Action::Types::Type>(17));
    auto* state = dynamic_cast<Action::SetWarState*>(war.get());
    Check(state && war->GetType() == 17 && static_cast<int>(state->m_eWarType) == -1 &&
          !state->m_bIsJointWar, "war type and joint-war defaults");
    state->m_eWarType = static_cast<GameCore::WarTypes>(0x12345678);
    state->m_bIsJointWar = true;
    Check(war->Snapshot().parameter == 0x12345678 && war->Snapshot().alternate, "joint war payload");
    auto promise = Action::SetPromise::Create(static_cast<Action::Types::Type>(31));
    auto* terms = dynamic_cast<Action::SetPromise*>(promise.get());
    Check(terms && static_cast<int>(terms->m_ePromiseType) == -1 && terms->m_iTurnPromiseMade == -1 &&
          !terms->m_bPromiseTurnedDown, "promise defaults");

    TestStatementLifetime<Statement::DeclareFriend>(Statement::DeclareFriend::statement_type);
    TestStatementLifetime<Statement::Delegation>(Statement::Delegation::statement_type);
    TestStatementLifetime<Statement::Embassy>(Statement::Embassy::statement_type);
    TestStatementLifetime<Statement::MakeAlliance>(Statement::MakeAlliance::statement_type);
    TestStatementLifetime<Statement::MakePeace>(Statement::MakePeace::statement_type);
    TestStatementLifetime<Statement::OpenBorders>(Statement::OpenBorders::statement_type);
    TestStatementLifetime<Statement::RenewAlliance>(Statement::RenewAlliance::statement_type);
    TestStatementLifetime<Statement::DeclareWar>(0xeabd49ad);
    TestStatementLifetime<Statement::Defeat>(Statement::Defeat::statement_type);
    TestStatementLifetime<Statement::Denounce>(Statement::Denounce::statement_type);
    TestStatementLifetime<Statement::FirstMeeting>(neutral);
    TestStatementLifetime<Statement::Greeting>(Statement::Greeting::statement_type);
    TestStatementLifetime<Statement::Response>(Statement::Response::statement_type);
    TestStatementLifetime<Statement::Warning>(0xbdc2fdab);
    TestStatementLifetime<Statement::MakeDemand>(Simulation::DealMessages::make_demand);

    struct Observed : Statement::DeclareFriend {
        int& drops;
        explicit Observed(int& count) : DeclareFriend(statement_type, 2, 4), drops(count) {}
        ~Observed() override { ++drops; }
    };
    int drops = 0;
    std::unique_ptr<Statement::Instance> proposal = std::make_unique<Observed>(drops);
    proposal->second_action = Action::StatementResult::Create(Fields{{7, 9}});
    auto transferred = std::move(proposal);
    Check(!proposal && !drops && transferred->proposed_action->enabled, "ownership transfers without cleanup");
    transferred.reset();
    Check(drops == 1, "base deletion reaches the concrete destructor exactly once");
}

void TestRegistry() {
    Check(StockStatements().size() == 49, "stock statement count");
    for (const auto& [type, factory] : StockStatements()) {
        Check(IsValidStatementType(type) && CreateStatement(type)->type == type && factory,
              "each stock entry resolves through its factory");
    }
    StatementRegistry registry;
    GameCore::Diplomacy::Statement::DeclareWar::Register(registry);
    Check(registry.size() == 22 && registry.at(0x1a57f59d)(4)->type == 4, "war statement registrations");
    Check(RegisterStatement(registry, 8, nullptr) && RegisterStatement(registry, 8, &GameCore::Diplomacy::Statement::DeclareWar::Create) &&
          IsValidStatementType(8, registry) && !CreateStatement(8, registry) && !CreateStatement(9, registry),
          "duplicate insert succeeds without replacing a null factory");
    AiStateInformation info{3, 0x80000023, 0xf0f01122};
    auto s_owner = CreateStatement(response, 2, 0, &info);
    auto& s = *s_owner;
    Check(s.from == 2 && s.to == 0 && s.GetAiInformation() == info &&
          !CreateStatement(0, 1, 2, &info), "optional metadata copied after factory success");
    auto decoded = CreateNoticeStatement(GameCore::Messages::DiplomacyStatement{s}.fields);
    Check(decoded->GetAiInformation() == AiStateInformation{3, info.reason, UINT32_MAX},
          "third word stays local");
    s.SetAiInformation({});
    Check(s.GetAiInformation() == AiStateInformation{} &&
          CreateStatement(response, 1, 2)->GetAiInformation() == AiStateInformation{}, "metadata reset");
    TestProposal<GameCore::Diplomacy::Statement::DeclareFriend>(0xc0b4a8bf, 0xc0b4a8bf, GameCore::Diplomacy::Action::SetFriend::CreateAction(2, 1, true, false));
    TestProposal<GameCore::Diplomacy::Statement::Delegation>(0xcb570780, 0xc08d3473, GameCore::Diplomacy::Action::SetDelegation::CreateAction(2, 1, true));
    TestProposal<GameCore::Diplomacy::Statement::Embassy>(0x3ab7164c, 0xe7bac8f1, GameCore::Diplomacy::Action::SetEmbassy::CreateAction(2, 1, true));
    TestProposal<GameCore::Diplomacy::Statement::MakeAlliance>(0x4e5674c5, 0xcae88246, GameCore::Diplomacy::Action::SetAllied::CreateAction(2, 1, true));
    TestProposal<GameCore::Diplomacy::Statement::OpenBorders>(0x2b27c6b5, 0xb4f9542d, GameCore::Diplomacy::Action::SetOpenBorders::CreateAction(2, 1, true));
    TestProposal<GameCore::Diplomacy::Statement::RenewAlliance>(0x0f46727f, 0x0f46727f, GameCore::Diplomacy::Action::RenewAlliance::CreateAction(2, 1, true));
}

void TestOwnedPayloads() {
    static_assert(std::is_abstract_v<Action::Instance>);
    static_assert(std::is_abstract_v<Statement::Instance>);
    static_assert(std::is_abstract_v<Statement::ProposeAction>);
    static_assert(std::has_virtual_destructor_v<Statement::ProposeAction>);
    auto result = Action::StatementResult::Create(static_cast<Action::Types::Type>(statement_result));
    auto& payload = dynamic_cast<Action::StatementResult&>(*result).result;
    payload = {{7, DealFields{{9, std::string(128, 'a')}}}};
    auto snapshot = result->Snapshot();
    payload.clear();
    result.reset();
    Check(std::get<DealFields>(snapshot.result.at(0).second).size() == 1, "result owns its nested fields");

    auto deal = Statement::MakeDeal::Create(Simulation::DealMessages::make_deal);
    deal->terms = std::get<DealFields>(snapshot.result.front().second);
    auto proposal = Statement::DeclareFriend::Create(Statement::DeclareFriend::statement_type);
    proposal->proposed_action = snapshot;
    proposal->second_action = snapshot;
    GameCore::Diplomacy::Session::Instance saved;
    {
        GameCore::Diplomacy::Session::Instance session{2, 3};
        session.history.push_back(*deal);
        session.pending.push_back(*proposal);
        proposal->proposed_action.reset();
        session.queued.push_back(*proposal);
        deal.reset();
        proposal.reset();
        saved = session;
        Check(dynamic_cast<Statement::DeclareFriend*>(&*saved.pending.front()) &&
              dynamic_cast<Statement::MakeDeal*>(&*saved.history.front()) &&
              &*saved.pending.front() != &*session.pending.front(), "session copies preserve concrete owners");
        session.pending.front()->second_action.reset();
    }
    Check(saved.history.front()->terms == std::get<DealFields>(snapshot.result.front().second) &&
          saved.pending.front()->proposed_action == snapshot && saved.pending.front()->second_action == snapshot &&
          !saved.queued.front()->proposed_action && saved.queued.front()->second_action == snapshot,
          "each session list retains independent deal and proposal payloads");
}

void TestToggleVariants() {
    struct Map : Data::TypedVariantMap {
        std::vector<Id> writes;
        mutable std::vector<Id> reads;
        void SignalKeyValueChanged(Data::VariantKey key, const Data::TypedVariant*) override {
            writes.push_back(key);
        }
        const Data::TypedVariant* FindVariant(Data::VariantKey key) const override {
            reads.push_back(key);
            return TypedVariantMap::FindVariant(key);
        }
    };
    const std::vector<Id> keys{0xecdf8382, 0x4d66d1e2, 0x9c594aff, 0x18383f56,
                               0x068cc46e, 0xec12c74a, 0xaa26a82a, 0x0a653b30};
    for (Id type : {Action::RenewAlliance::action_type, Action::SetAllied::action_type,
                    Statement::Denounce::statement_type, Action::SetEmbassy::action_type,
                    Action::SetOpenBorders::action_type}) {
        auto create = StockMessages().actions.at(type);
        auto owner = create(static_cast<Action::Types::Type>(type));
        owner->SetAiState({-7, 0x87654321, 23});
        owner->SetFromPlayer(-3);
        owner->SetToPlayer(5);
        owner->SetFlags(0xf0000000);
        owner->SetSubType(31);
        Map patch;
        patch.SetVariant(keys.back(), -1);
        patch.reads.clear();
        owner->FromVariants(patch);
        Check(patch.reads == keys && owner->Snapshot().enabled, "ordered lookups and signed state conversion");
        Data::TypedVariantMap missing;
        missing.SetVariant(keys[3], 6);
        owner->FromVariants(missing);
        Check(owner->Snapshot().enabled && owner->GetToPlayer() == 6, "missing state preserves prior value");
        Map map;
        owner->ToVariants(map);
        Check(map.writes == keys && map.size() == 8 &&
              map.at(keys[2]).GetType() == Data::VariantValueType::dvt_Int32 &&
              map.at(keys[5]).GetType() == Data::VariantValueType::dvt_UInt32 &&
              map.at(keys.back()).GetType() == Data::VariantValueType::dvt_Bool,
              "base keys precede typed state");
        auto copy = create(static_cast<Action::Types::Type>(0));
        copy->FromVariants(map);
        auto expected = owner->Snapshot();
        expected.ai_auxiliary = UINT32_MAX;
        Check(copy->Snapshot() == expected, "typed action round trip omits local AI metadata");
        auto fields = GameCore::Messages::DiplomacyAction{expected}.fields;
        Check(std::get<bool>(fields.at(keys.back())) && CreateAction(fields) == expected,
              "message dispatch restores registered toggle owner");
        fields[keys.back()] = Fields{};
        Check(!CreateAction(fields)->enabled, "non-scalar state converts to false");
        patch.SetVariant(keys.back(), 1.0f);
        owner->FromVariants(patch);
        owner->ToVariants(map);
        Check(!owner->Snapshot().enabled && !static_cast<bool>(map.at(keys.back())),
              "unsupported state conversion overwrites true with false");
    }
}

void TestActionFields() {
    Check(!CreateAction(55) && !CreateAction(55, 0, 1) && CreateAction(delegation)->to == -1,
          "unregistered and default action");
    auto a = CreateAction(delegation, 0, 1).value();
    a.flags = 3;
    a.ai_state = 4;
    a.reason = 77;
    a.subtype = 42;
    ActionFields fields;
    a.ToVariants(fields);
    Check(fields == ActionFields{{0xecdf8382, delegation}, {0x4d66d1e2, 42u}, {0x9c594aff, 0},
                                 {0x18383f56, 1}, {0x068cc46e, 3u}, {0xec12c74a, 4u},
                                 {0xaa26a82a, 77u}}, "action keys");
    Simulation::Diplomacy::ActionValue copy{-1, -1, 0};
    copy.FromVariants(fields);
    Check(copy == a, "base action");
    a.enabled = true;
    a.DelegationToVariants(fields);
    copy.DelegationFromVariants(fields);
    Check(copy == a && std::get<bool>(fields.at(0x0a653b30)), "delegation flag");
    a.alternate = true;
    a.FriendToVariants(fields);
    copy.FriendFromVariants(fields);
    Check(copy == a && std::get<bool>(fields.at(0xff452b8e)), "friend flags");
    a.parameter = 4;
    a.duration = 8;
    a.PromiseToVariants(fields);
    copy.PromiseFromVariants(fields);
    Check(copy == a && std::get<Int>(fields.at(0x64540af5)) == 1, "promise uses integer");
    const std::vector<Id> wars{0x80123456};
    Check(WarTypeHash(0, wars) == wars.front() && WarTypeHash(1, wars) == UINT32_MAX &&
          WarTypeHash(0x800, wars) == 0x800, "war index and passthrough");
    a.parameter = 0;
    a.WarToVariants(fields);
    copy.WarFromVariants(fields, wars);
    Check(Id(copy.parameter) == wars.front() && copy.alternate, "resolve war definitions");

    GameCore::Diplomacy::Statement::FirstMeeting s{1, 0, exchange};
    auto result = Simulation::Diplomacy::ActionValue::CreateResult(s);
    fields.clear();
    result.ResultToVariants(fields);
    Simulation::Diplomacy::ActionValue restored{-1, -1, 0};
    restored.ResultFromVariants(fields);
    Check(restored == result && result.type == statement_result &&
          result.result == GameCore::Messages::DiplomacyStatement(s).fields, "owned result payload");
}

struct Game : Simulation::TurnEffects {
    GameCore::Phase::Processor turns;
    Simulation::Messages::Manager queue;
    GameCore::Diplomacy::Manager game;

    Game() {
        turns.new_game = turns.hotseat = turns.any_multiplayer = false;
        turns.active_count = 1;
        turns.phase = turns.local_player = game.local_player = 0;
        turns.players[0] = {.valid=true, .alive=true, .human=true, .major=true, .active=true};
        turns.players[1] = {.valid=true, .alive=true, .major=true};
        game.players[0].active = true;
        game.players[1].ai = true;
        game.ever_alive = {0, 1};
        queue.Initialize();
        queue.BindTurns(turns, *this);
        Simulation::Messages::BindDiplomacy(queue, game, turns, *this);
    }

    std::vector<Id> approvals{};
    bool ApproveTurnUnready(Int player, Id reason) override {
        Check(player == 0, "unready owner");
        approvals.push_back(reason);
        return true;
    }
    void BeginPlayerTurn(Int) override {}
    void BeginWorldTurn(Int) override {}
    void BeginPhase(Int) override {}
    void DoTurnActivate(Int, bool) override {}
    void DoTurn(Int) override {}
    void DoInactiveAITurn(Int) override {}
    void ReportTurn(Simulation::TurnReport) override {}
    Int EndTurnBlockingState(Int, bool) override { return 0; }
    bool IsDoneTurn(Int) override { return false; }
    void DoSetTurnComplete(Int, Id) override {}
    bool DoAutomation(Int) override { return false; }
    void DoTurnDeactivate(Int) override {}
    void EndPhase(Int) override {}
    void EndPlayerTurn(Int) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(Simulation::RoundReport) override {}
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Int) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override { throw std::logic_error("expected bound manager"); }
};

void TestRequests() {
    Game f;
    auto& m = f.game;
    Check(GetPlayer1FromID(0xffff0007) == 7 && GetPlayer2FromID(0xfffe0003) == 65534 &&
          m.GetSessionMemberType(1) == 1 && m.GetSessionMemberType(2) == -1 &&
          m.GetSessionMemberType(0) == 2 && m.GetSessionMemberType(0x10001) == 0, "packed players");
    Check(!m.RequestSession(0, 1, 4) && !m.AddStatement(1, 0, neutral) &&
          !m.AddResponse(1, 0, positive) && !m.AddCommand(1, 0, 0) && !m.CloseSession(1) &&
          !m.ProcessSession(1, 0, 0, {}), "missing type or session");
    m.players[1].alive = false;
    Check(!m.RequestSession(0, 1, neutral), "dead target");
    m.players[1].alive = true;
    m.players[1].major = false;
    Check(!m.RequestSession(0, 1, neutral), "minor target");
    m.players[1].major = true;
    Fields fields{{0x1226a98f, 99u}, {0x9bba1fc1, 8u}};
    Check(m.RequestSession(0, 1, neutral, &fields) && !m.RequestSession(1, 0, response), "request once");
    auto& s = m.open.front();
    Check(s.pending.front()->response == 8 && s.pending.front()->subtype == 99 &&
          s.pending.front()->session == 1 && s.pending.front()->initiator == 0 &&
          f.queue.HasPendingMessages(), "payload applied before adding to session");
    f.queue.ProcessMessages();
    Check(s.history.size() == 1 && s.pending.empty() && s.history.front()->response == 8,
          "queued request reaches history");
    Check(s.AddStatement(1, response, &fields, m) && s.pending.back()->to == 0 &&
          m.AddStatement(1, 0, response) && s.pending.back()->to == 1, "choose other participant");
    f.queue.ProcessMessages();
    Check(s.history.size() == 3 && s.pending.empty(), "statement execution drains outgoing");
    Check(s.AddResponse(0, positive, &fields, m) && s.pending.back()->response == positive &&
          s.pending.back()->subtype == 99, "response uses history");
    GameCore::Diplomacy::Session::Instance empty{0, 1};
    Check(empty.AddResponse(1, 17, &fields, m) && empty.pending.back()->type == response &&
          empty.pending.back()->to == 0 && empty.pending.back()->response == 17, "fallback response");
    s.Process(99, 0, fields);
    Check(m.ProcessSession(1, 99, 0, fields) && s.pending.size() == 1, "other commands no-op");
    Check(s.AddCommand(11, 0, &fields, m) && m.AddCommand(1, 12, 1) && s.Close(0, m) &&
          m.CloseSession(1) && !m.open.empty(), "commands wait for delivery");
    f.queue.ProcessMessages();
    Check(m.open.empty() && m.closed.size() == 1, "duplicate close");
    m.players[2].ai = true;
    Check(m.RequestSession(1, 2, response) && !m.open.front().pending.empty(),
          "typed request still queues between AI-controlled participants");
}

void TestDelivery() {
    Game f;
    auto& m = f.game;
    GameCore::Diplomacy::Statement::FirstMeeting s{1, 0, neutral};
    m.diplomacy_enabled = false;
    Check(!m.ProcessStatement(0, 1, GameCore::Messages::DiplomacyStatement{s}.fields), "disabled statement rejected");
    m.diplomacy_enabled = true;
    Check(!m.ProcessStatement(1, 0, {}) && m.ProcessStatement(8, 9, GameCore::Messages::DiplomacyStatement{s}.fields) &&
          m.open.front().history.back()->from == 1, "embedded endpoints win");
    m.open.front().pending.push_back(s);
    GameCore::Messages::DiplomacyStatement{}.Execute(m);
    Check(m.open.front().history.size() == 2 && !f.turns.players[0].turn_updates,
          "even rejected statement drains queue without turn update");
    std::vector<Simulation::Diplomacy::ActionValue> actions;
    m.process_action = [&](Simulation::Diplomacy::ActionValue a) { actions.push_back(a); };
    Simulation::Diplomacy::ActionValue incoming{1, 0, delegation};
    incoming.enabled = true;
    incoming.flags = 4;
    m.actions = {{delegation, 1, 0}, {delegation, 0, 1}, incoming};
    Check(!m.ProcessAction(1, 0, {}) && !m.SendAction(1, 0, 7) &&
          m.ProcessAction(8, 9, GameCore::Messages::DiplomacyAction{incoming}.fields) &&
          actions == std::vector{incoming} && m.actions.size() == 2 && m.actions.back() == incoming,
          "decoded action removes first key match irrespective of flags");
    Check(m.ProcessAction(1, 0, {{0xecdf8382, delegation}}) && actions.back().from == 1 &&
          actions.back().to == 0, "action falls back to outer endpoints");
    ActionFields parameters{{0x0a653b30, true}};
    Check(m.SendAction(0, 1, delegation, &parameters) && m.SendActionFrom(0, incoming, 1) &&
          !m.SendAction({}, 1) && m.SendAction(incoming, 1) && actions.back().flags == 5,
          "broadcast, sender override and immediate execution");
    f.queue.ProcessMessages();
    Check(actions.size() == 5 && actions[3].from == 0 && actions[3].enabled &&
          actions.back().from == 1 && actions.back().flags == 7 && f.turns.players[0].turn_updates == 2,
          "authority bit preserves gameplay endpoints");
    GameCore::Messages::DiplomacyAction{}.Execute(m, f.turns, f);
    Check(f.turns.players[0].turn_updates == 3, "action rejection still runs game update");
    GameCore::Messages::DiplomacySession{1, close_command, 0}.Execute(m, f.turns, f);
    Check(f.turns.players[0].turn_updates == 3 && m.closed.size() == 1, "active human skips update");

    Game simultaneous;
    simultaneous.turns.phases.front().mode = GameCore::Definition::TurnPhase::simultaneous;
    simultaneous.turns.players[0].active = false;
    simultaneous.turns.players[0].turn_complete = true;
    simultaneous.turns.active_count = 0;
    bool delivered = false;
    simultaneous.game.process_action = [&](const Simulation::Diplomacy::ActionValue&) {
        delivered = simultaneous.turns.players[0].active && !simultaneous.turns.players[0].turn_complete;
    };
    Check(simultaneous.game.SendAction(0, 1, delegation), "inactive human action send");
    simultaneous.queue.ProcessMessages();
    Check(delivered && simultaneous.approvals == std::vector<Id>{0xd60b7e54, 0x0a99df6c},
          "unready broadcast and execution precede action");
    Game close;
    close.turns.players[0].active = false;
    close.turns.players[1].active = true;
    close.turns.needs_update = true;
    GameCore::Messages::DiplomacySession{0, close_command, 0}.Execute(close.game, close.turns, close);
    Check(close.turns.needs_update, "two human members skip update");
    close.game.open.push_back({1, 0});
    close.game.open.front().pending.push_back(s);
    GameCore::Messages::DiplomacySession{99, close_command, 0}.Execute(close.game, close.turns, close);
    Check(!close.turns.needs_update && close.turns.players[1].turn_updates == 1 &&
          close.game.open.front().history.size() == 1, "even missing session can advance game");
}

void TestQueuedPeace() {
    using namespace Simulation::Deals;
    for (auto [reply, elapsed] : {std::pair{positive, 10}, std::pair{positive, 9},
                                 std::pair{0x164480cdu, 10}, std::pair{0x8fb405fdu, 10}}) {
        Game f;
        auto& m = f.game;
        f.turns.players[1].human = true;
        m.players[1].ai = false;
        GameCore::Player::Treasury money{0};
        Simulation::TreasuryInputs gold;
        GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
        GameCore::Player::Diplomacy players[2];
        GameCore::Game::DiplomaticRelations relations{2};
        const Int alive[]{0, 1};
        Treaties treaties{relations, {}, {}, alive};
        Context context;
        context.treaties = &treaties;
        GameCore::Diplomacy::Deal::Manager deals{context};
        m.deal_manager = &deals;
        WarContext world{context};
        world.Bind(m);
        for (Int id : alive) {
            players[id].player = id;
            relations.players[id] = &players[id];
            context.players.emplace(id, Player{money, gold, stock});
        }
        context.turn = 4;
        players[1].DeclareWarOn(0, War::surprise, false, false, false, world);
        players[1].weariness[0] = 2150;
        players[0].weariness[1] = 600;
        context.turn += elapsed;
        // Exercise the initiating host's own action, statement and close messages.
        Check(m.SendAction(GameCore::Diplomacy::Action::SetWarState::Create(0, 1, War::peace, false)) && m.open.empty(),
              "local request starts with a queued action");
        f.queue.ProcessMessages();
        Check(m.open.empty() && m.closed.size() == 1 && m.closed.front().history.size() == 1 &&
              m.closed.front().history.front()->proposed_action ==
                  GameCore::Diplomacy::Action::SetWarState::Create(0, 1, War::peace, false) && context.AtWar(0, 1),
              "local sender closes after broadcasting without making peace");

        const auto peace = GameCore::Diplomacy::Action::SetWarState::Create(1, 0, War::peace, false);
        f.queue.QueueMessage(1, Encode(GameCore::Messages::DiplomacyAction{peace}));
        Check(m.open.empty() && context.AtWar(0, 1), "queued peace request");
        f.queue.ProcessMessages();
        auto& session = m.open.front();
        const auto& proposal = *session.pending.front();
        Check(proposal.type == GameCore::Diplomacy::Statement::MakePeace::statement_type && proposal.proposed_action == peace &&
              proposal.initiator == 1 && session.history.empty() && context.AtWar(0, 1),
              "request creates a directed pending proposal before the sender's statement arrives");

        Int reports = 0;
        world.report_statement = [&](Id event, const Fields& fields) {
            Check(event == 0xfc731e25 && CreateNoticeStatement(fields)->proposed_action == peace,
                  "local recipient sees the original proposal");
            ++reports;
        };
        f.queue.QueueMessage(1, Encode(GameCore::Messages::DiplomacyStatement{proposal}));
        f.queue.ProcessMessages();
        Check(reports == 1 && session.history.size() == 1 && session.pending.empty() &&
              context.AtWar(0, 1), "proposal waits for external human choice");
        std::string events;
        const auto deliver = m.broadcast_action;
        m.broadcast_action = [&](const auto& action, Id flags) {
            Check(flags == 3 && action.from == 1 && action.to == 0 && action.parameter == -1 &&
                  context.AtWar(0, 1), "recipient sends in original direction before settlement");
            events += 'a';
            deliver(action, flags);
        };
        relations.effects.signal = [&](RelationSignal type, Int from, Int to, Int) {
            Check(type == RelationSignal::peace && from == 1 && to == 0 && !context.AtWar(0, 1) &&
                  m.HasOpenSession(0, 1), "action precedes queued close");
            events += 'p';
        };
        m.report_closed = [&](Id id) { Check(id == 1, "closed pair"); events += 'c'; };
        Check(m.AddResponse(session.id, 0, reply) && !session.pending.front()->proposed_action &&
              events.empty() && context.AtWar(0, 1), "reply awaits decode without a nested action");
        f.queue.ProcessMessages();
        const bool accepted = reply == positive, settled = accepted && elapsed == 10;
        Check(events == (settled ? "apc" : accepted ? "ac" : "c") && m.open.empty() &&
              m.closed.size() == 2 && session.history.size() == 2 &&
              session.history.back()->proposed_action.has_value() == !accepted &&
              session.history.front()->proposed_action == peace, "history owns only the unsent actions");
        Check(context.AtWar(1, 0) == !settled && players[0].at_war[1] == !settled &&
              relations.GetWarChangedTurn(0, 1) == (settled ? context.turn : 4) &&
              players[1].weariness[0] == (settled ? 150 : 2150) &&
              players[0].weariness[1] == (settled ? 0 : 600) &&
              !GameCore::Diplomacy::Deal::Item::Agreements::Find(deals, 0, 1, GameCore::Diplomacy::Deal::Item::Agreements::peace),
              "only legal acceptance changes war and weariness, with no invented deal item");
    }
}

void TestRestore() {
    Game f;
    auto& m = f.game;
    GameCore::Diplomacy::Statement::FirstMeeting s{1, 0, neutral};
    auto other = s;
    other.subtype = 5;
    GameCore::Reporting::Notification::PlayerNotifications notices[2];
    for (Int i : {0, 1}) {
        auto& p = m.players[i];
        p.notifications = &notices[i];
        for (Id id : {2, 3, 4}) {
            notices[i].records.push_back({.type=0xe661da67, .locks=1, .id=id});
            p.notice_statements[id] = GameCore::Messages::DiplomacyStatement{id == 3 ? other : s}.fields;
        }
    }
    m.DismissMatching(0, other);
    Check(notices[0].Find(3)->dismissed && !notices[1].Find(3)->dismissed, "one owner");
    m.DismissMatching(other);
    Check(notices[1].Find(3)->dismissed && !notices[0].Find(2)->dismissed, "two owners");
    GameCore::Messages::DiplomacySession malformed{1, restore_command, 0};
    malformed.Execute(m, f.turns, f);
    Check(m.open.empty() && !notices[0].Find(2)->dismissed, "no embedded type");
    auto payload = GameCore::Messages::DiplomacyStatement{s}.fields;
    Check(NoticeRecipient(payload) == 0 && NoticeRecipient({}) == -1 &&
          CreateNoticeStatement(payload)->type == neutral && !CreateNoticeStatement({}),
          "restore lookup");
    ActivateStatement({}, f.queue, 0);
    Notice notice{1, 0};
    ActivateNotice(notice, payload, m, f.queue, true);
    Check(!f.queue.HasPendingMessages() && !notice.expired, "paused human or missing type");
    m.players[0].active = false;
    ActivateNotice(notice, payload, m, f.queue, false);
    Check(!notice.expired && !f.queue.HasPendingMessages(), "inactive recipient");
    m.players[0].active = true;
    m.local_player = 1;
    GameCore::Messages::DiplomacySession restore{restore_command, s};
    restore.Execute(m, f.turns, f);
    Check(notices[0].Find(2)->dismissed && notices[0].Find(4)->dismissed &&
          notices[1].Find(2)->dismissed && m.open.empty(), "dismiss before checking recipient");
    m.local_player = 0;
    ActivateNotice(notice, payload, m, f.queue, false);
    Check(notice.expired && f.queue.HasPendingMessages() && m.open.empty(), "expire before delivery");
    f.queue.ProcessMessages();
    Check(m.GetActiveSession() && m.open.front().history.size() == 1 && m.RestoreSession(s) &&
          m.open.front().history.size() == 2, "restore and process, then reuse session");
    m.players[1].major = false;
    m.open.front().queued.push_back(s);
    restore.Execute(m, f.turns, f);
    Check(m.open.front().history.size() == 3, "process still runs after failed restore");
    m.players[1].major = true;
    m.players[0].ai = true;
    Check(!m.RestoreSession(s), "no human participant");
}

namespace init = Simulation::Initialization;

struct MapSetup : init::Effects {
    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Id ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Id) override { throw std::runtime_error("unexpected map setup"); }
};

struct ProposalGame : Game {
    GameCore::Player::Treasury treasury[2]{GameCore::Player::Treasury{0}, GameCore::Player::Treasury{1}};
    Simulation::TreasuryInputs gold;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    GameCore::Player::Diplomacy players[2];
    GameCore::Game::DiplomaticRelations relations{2};
    Simulation::Deals::Treaties treaties{relations};
    Simulation::Deals::Context context;
    WarContext world{context};
    ProposalEffects effects{world, 25, 50, 8};

    ProposalGame() {
        context.turn = 19;
        context.treaties = &treaties;
        for (Int id : {0, 1}) {
            players[id].player = id;
            relations.players[id] = &players[id];
            context.players.emplace(id, Simulation::Deals::Player{treasury[id], gold, stock});
        }
        game.proposals = &effects;
    }
};

template<class T>
void CheckStatementType(Id kind, Id action) {
    T blank{kind};
    auto factory = T::Create(kind);
    StatementRegistry registry;
    T::Register(registry);
    Check(blank.type == kind && factory->type == kind && factory->session == UINT32_MAX &&
          registry.at(kind)(72)->type == 72 && T::GetActionType() == action &&
          !T::ActionRequiresResponse() && T::IsValid(), "stock statement registration and defaults");
}

void TestSessionSetup() {
    Game scheduler;
    GameCore::Diplomacy::Manager sessions;
    MessageRegistry registry;
    NameRows rows{{"MOOD"}, {"STATEMENT"}, {"SUBTYPE"}, {"MODIFIER", "MOOD"}};
    sessions.Initialize(registry, rows, nullptr);
    Check(scheduler.diplomacy != &sessions && !registry.GetKeyName(0) &&
          registry.statements == StockStatements() && registry.actions == StockMessages().actions &&
          registry.keys == StockMessages().keys && registry.names.size() == 23, "registration without a game");
    for (const char* name : {"MOOD", "STATEMENT", "SUBTYPE", "MODIFIER", "AI", "HUMAN", "CLOSE",
                             "RESTORE", "INITIAL", "ACKNOWLEDGE", "POSITIVE", "NEGATIVE", "RESPONSE_IGNORE"}) {
        const auto* value = registry.GetKeyName(GameCore::Utilities::MakeHash(name));
        Check(value && std::string_view(value) == name, "name registry includes query and fixed keys");
    }

    MapSetup effects;
    GameCore::Configuration::Game::Instance config;
    GameCore::Random gameplay, map;
    init::Initializer game{config, scheduler.turns, gameplay, map, effects};
    MessageRegistry live;
    SessionSetup setup{sessions, live, scheduler, rows};
    game.diplomacy_setup = &setup;
    Check(game.InitializeGame() && scheduler.diplomacy == &sessions && live.names == registry.names &&
          live.keys == registry.keys && !gameplay.calls && !map.calls, "startup binds live sessions without draws");
    sessions.open.emplace_back(0, 1);
    const SessionSetup::TurnEnded ended{*scheduler.diplomacy};
    ended(9);
    Check(sessions.open.empty() && sessions.closed.size() == 1, "turn listener closes the session");
    ended(10);
    Check(sessions.closed.size() == 1, "empty turn skips session cleanup");
    sessions.open.emplace_back(0, 1);
    sessions.SetActiveSession(1);
    sessions.actions.emplace_back(7, 0, 1);
    sessions.pending_deals.emplace_back(1, 0);
    Check(sessions.GetActiveSession(), "select live session before teardown");
    sessions.Uninitialize(live, &scheduler);
    Check(!scheduler.diplomacy && live.names.empty() && live.statements.empty() && live.actions.empty() &&
          sessions.open.empty() && sessions.closed.empty() && sessions.actions.empty() &&
          sessions.pending_deals.size() == 1 && live.keys == registry.keys,
          "teardown leaves pending deals and shared key declarations intact");
    sessions.open.emplace_back(0, 1);
    Check(!sessions.GetActiveSession(), "teardown clears the active session independently of its ID");
}

void TestMessageRegistry() {
    MessageRegistry m;
    m.RegisterName(nullptr);
    Check(m.names.empty() && &m.GetVariantManager() == &m.keys, "one default key manager");
    m.RegisterStatementKeys();
    m.RegisterMakeDeal();
    Check(m.keys.size() == 16 && m.keys[2] == VariantKeys::value_type{0x381588cb, 3} &&
          m.keys.back() == VariantKeys::value_type{0x26f0905f, 5} &&
          m.statements.at(0x84e9dc8a)(41)->type == 41, "statement and deal key declarations");
    m.RegisterActionKeys();
    Check(m.keys.size() == 24 && !m.keys.back().second, "name-only action result fields");
    m.RegisterWar();
    m.RegisterDelegation();
    m.RegisterEmbassy();
    m.RegisterOpenBorders();
    m.RegisterFriendship();
    m.RegisterDenouncement();
    m.RegisterAlliance();
    m.RegisterResult();
    m.RegisterPromise();
    m.RegisterRenewal();
    Check(m.keys == StockMessages().keys && m.keys.size() == 30 &&
          m.keys[26] == VariantKeys::value_type{0xdb0ea53b, 2} && m.actions.size() == 10 &&
          m.names.size() == 10, "ordered shared registrations");
    for (const auto& [id, name] : m.names) {
        Check(GameCore::Utilities::MakeHash(name.c_str()) == id && m.actions.at(id)(static_cast<GameCore::Diplomacy::Action::Types::Type>(id))->Snapshot() == CreateAction(id),
              "factory type matches the registered action name");
    }
    m.names[GameCore::Diplomacy::Statement::Denounce::statement_type] = "retained";
    m.RegisterName("DENOUNCE");
    Check(m.names.at(GameCore::Diplomacy::Statement::Denounce::statement_type) == "retained" &&
          m.RegisterAction(77, nullptr) && m.RegisterAction(77, GameCore::Diplomacy::Action::SetDenounced::Create) &&
          !m.actions.at(77), "first name and factory remain authoritative");
}

void TestStockStatements() {
    CheckStatementType<GameCore::Diplomacy::Statement::Defeat>(0x07ad627c, UINT32_MAX);
    CheckStatementType<GameCore::Diplomacy::Statement::Denounce>(0x95fde458, 0x95fde458);
    CheckStatementType<GameCore::Diplomacy::Statement::Response>(response, UINT32_MAX);
    CheckStatementType<GameCore::Diplomacy::Statement::FirstMeeting>(neutral, UINT32_MAX);
    CheckStatementType<GameCore::Diplomacy::Statement::Greeting>(0x7f2fc718, UINT32_MAX);
    const auto meeting = GameCore::Diplomacy::Statement::FirstMeeting::Create(1, 0);
    Check(meeting.type == GameCore::Diplomacy::Statement::Greeting::statement_type && meeting.from == 1 && meeting.to == 0 &&
          GameCore::Diplomacy::Statement::FirstMeeting::GetHospitalityCityLocation(meeting) == PlotCoord::Default(),
          "endpoint-only meeting factory uses the greeting key");
    auto packet = GameCore::Messages::DiplomacyStatement{meeting};
    Check(packet.fields.size() == 12 && packet.fields.back().first == 0xa005ae08 &&
          !CreateNoticeStatement(packet.fields)->meeting_instance,
          "meeting writes the city before the greeting key selects the receiving factory");
    const auto generic = GameCore::Diplomacy::Statement::Response::Create(1, 0);
    GameCore::Diplomacy::Session::Instance session{1, 0};
    GameCore::Diplomacy::Statement::Response::Process(generic, &session);
    Check(generic.type == response && generic.from == 1 && generic.to == 0 && session.pending.empty(),
          "generic response is inert");
    const AiStateInformation info{2, 9, 77};
    const auto defeated = GameCore::Diplomacy::Statement::Defeat::Create(0, 1, &info);
    const auto denounced = GameCore::Diplomacy::Statement::Denounce::Create(1, 0, &info);
    Check(defeated.initiator == 0 && defeated.to == 1 && defeated.GetAiInformation() == info &&
          denounced.initiator == 1 && denounced.to == 0 && denounced.GetAiInformation() == info,
          "announcement factories set the initiator");
    auto greeting = GameCore::Diplomacy::Statement::Greeting::Create(1, 0);
    Fields fields;
    GameCore::Diplomacy::Statement::Greeting::ToVariants(greeting, fields, nullptr);
    auto copy = GameCore::Diplomacy::Statement::Greeting::Create(3, 0, 1);
    Check(copy.type == 3 && copy.from == 0 && copy.to == 1, "custom greeting type");
    GameCore::Diplomacy::Statement::Greeting::FromVariants(copy, fields);
    auto reply_owner = GameCore::Diplomacy::Statement::Greeting::MakeResponse(copy, 9, 42, {});
    const auto& reply = *reply_owner;
    Check(fields == GameCore::Messages::DiplomacyStatement{greeting}.fields && copy.type == GameCore::Diplomacy::Statement::Greeting::statement_type &&
          reply.from == 0 && reply.to == 1 && reply.response == 9 && reply.subtype == 42,
          "greeting uses base fields and reply");
    StatementRegistry registry;
    GameCore::Diplomacy::Statement::Warning::Register(registry);
    GameCore::Diplomacy::Statement::Warning warning{0x379ac48b};
    const auto w = GameCore::Diplomacy::Statement::Warning::Create(0xbdc2fdab, 1, 0, &info);
    Check(registry.size() == 9 && GameCore::Diplomacy::Statement::Warning::Create(warning.type)->from == -1 &&
          GameCore::Diplomacy::Statement::Warning::GetActionType(warning.type) == UINT32_MAX && GameCore::Diplomacy::Statement::Warning::GetActionType(w.type) == 0x7a5c1020 &&
          w.GetAiInformation() == info && w.initiator == -1 && !GameCore::Diplomacy::Statement::Warning::ActionRequiresResponse() &&
          GameCore::Diplomacy::Statement::Warning::IsValid(), "nine warning kinds, optional metadata and promise lookup");

    auto result = GameCore::Diplomacy::Action::StatementResult{statement_result}.Snapshot();
    auto promise = GameCore::Diplomacy::Action::SetPromise{GameCore::Diplomacy::Action::SetPromise::action_type}.Snapshot();
    auto denounce = GameCore::Diplomacy::Action::SetDenounced{GameCore::Diplomacy::Statement::Denounce::statement_type}.Snapshot();
    Check(result.result.empty() && promise.duration == -1 && promise.parameter == -1 && !denounce.enabled &&
          CreateAction(statement_result) == result && CreateAction(promise.type) == promise &&
          CreateAction(denounce.type) == denounce, "default actions and factories");
    auto nested = GameCore::Diplomacy::Action::StatementResult::Create(fields);
    fields.clear();
    Check(nested.from == 1 && nested.to == 0 && nested.result == GameCore::Messages::DiplomacyStatement{greeting}.fields &&
          GameCore::Diplomacy::Action::StatementResult::Create(Fields{{0x18383f56, 4}}).from == -1, "result copies fields and sparse endpoints");
    std::vector<Id> keys;
    GameCore::Diplomacy::Manager manager;
    Check(GameCore::Diplomacy::Action::SetPromise::IsValid() && GameCore::Diplomacy::Action::SetPromise::TestProcess(&keys) && GameCore::Diplomacy::Action::StatementResult::IsValid() &&
          GameCore::Diplomacy::Action::StatementResult::TestProcess(&keys) && keys.empty() && IsValidActionType(promise.type) &&
          !IsValidActionType(77) && manager.TestAction(&promise, nullptr) &&
          manager.TestAction(&denounce, nullptr) && manager.TestAction(&result, &keys) &&
          !manager.TestAction(nullptr, &keys), "base and specialized action probes");
    const ActionFields war_fields{{0x0a653b30, Int(0x8123)}};
    Check(!manager.TestAction(0, 1, GameCore::Diplomacy::Action::SetWarState::type, &war_fields, &keys) &&
          keys == std::vector<Id>{0x9e3cae9f, 0x90d3d457} && !manager.TestAction(0, 1, 77, nullptr, &keys),
          "typed probe always returns false, preserving output");
    manager.diplomacy_enabled = false;
    Check(!manager.TestAction(&result, &keys), "disabled probe");
}

void TestAnnouncements() {
    ProposalGame f;
    auto& m = f.game;
    auto& session = m.open.emplace_back(0, 1);
    auto& p = f.effects;
    std::vector<Id> reported;
    f.world.report_statement = [&](Id event, const Fields& fields) {
        Check(event == 0xfc731e25, "local report type");
        reported.push_back(CreateNoticeStatement(fields)->type);
    };
    auto loss = GameCore::Diplomacy::Statement::Defeat::Create(0, 1);
    loss.session = 1;
    loss.response = initial;
    loss.subtype = 42;
    GameCore::Diplomacy::Statement::Defeat::Process(loss, &session, m, p);
    Check(session.pending.size() == 1 && session.pending.front()->from == 1 &&
          session.pending.front()->subtype == 0xb6fa1284 && !session.pending.front()->response,
          "defeat resets the subtype on the fixed reply");
    m.ProcessPending();
    Check(reported == std::vector<Id>{loss.type}, "local reply reaches report through session dispatch");
    auto greeting = GameCore::Diplomacy::Statement::Greeting::Create(0, 1);
    greeting.session = 1;
    greeting.response = initial;
    greeting.subtype = 17;
    GameCore::Diplomacy::Statement::Greeting::Process(greeting, &session, m, p);
    Check(session.pending.front()->subtype == 17, "greeting retains subtype");
    m.ProcessPending();
    Check(reported.back() == greeting.type, "incoming greeting");
    m.broadcast_statement = {};
    const std::pair<const char*, Id> choices[] = {
        {"CHOICE_DECLARE_FRIENDSHIP", 0xc0b4a8bf}, {"CHOICE_DIPLOMATIC_DELEGATION", 0xcb570780},
        {"CHOICE_RESIDENT_EMBASSY", 0x3ab7164c}, {"CHOICE_OPEN_BORDERS", 0x2b27c6b5},
        {"CHOICE_DENOUNCE", 0x95fde458}, {"CHOICE_RENEW_ALLIANCE", 0x0f46727f}
    };
    for (auto [choice, kind] : choices) {
        greeting.response = GameCore::Utilities::MakeHash(choice);
        GameCore::Diplomacy::Statement::Greeting::Process(greeting, &session, m, p);
        Check(session.pending.size() == 1 && session.pending.front()->type == kind &&
              session.pending.front()->from == 0 && session.pending.front()->to == 1,
              "greeting routes a selected response to a statement");
        session.pending.clear();
    }
    greeting.response = 33;
    GameCore::Diplomacy::Statement::Greeting::Process(greeting, &session, m, p);
    Check(session.pending.empty(), "unknown greeting choice ignored");
    std::string notice;
    m.send_notice = [&](Int recipient, Id kind, const Fields& fields) {
        Check(kind == 0xe661da67 && recipient == 1 && fields == GameCore::Messages::DiplomacyStatement{greeting}.fields,
              "notice holds the original typed statement");
        notice += 's';
    };
    m.after_notice = [&](Int to) { Check(to == 1, "after-notice target"); notice += 'u'; };
    greeting.SendNotification(nullptr, true, m);
    Check(notice.empty(), "already delivered");
    greeting.SendNotification(nullptr, false, m);
    m.any_multiplayer = true;
    m.local_player = 2;
    Check(!m.ProcessStatement(greeting) && notice == "susu" && m.open.empty(),
          "send then update before abandoning a nonlocal pair");
}

void TestDenouncement() {
    ProposalGame f;
    auto& m = f.game;
    auto& p = f.effects;
    p.grievances_for_denouncement = 15;
    auto& r = f.relations;
    const AiStateInformation info{4, 0x1234, 77};
    const auto action = GameCore::Diplomacy::Action::SetDenounced::Create(0, 1, true, &info);
    p.valid_action = [](Int from, Id kind, Int to) {
        return from == 0 && to == 1 && kind == 0xa9b9dcbf;
    };
    Check(action.GetAiState() == info && GameCore::Diplomacy::Action::SetDenounced::IsValid(action, p) &&
          !GameCore::Diplomacy::Action::SetDenounced::IsValid(GameCore::Diplomacy::Action::SetDenounced::Create(1, 0, true), p) &&
          GameCore::Diplomacy::Action::SetDenounced::IsValid(GameCore::Diplomacy::Action::SetDenounced::Create(1, 0, false), p) &&
          !GameCore::Diplomacy::Action::SetDenounced::IsValid(GameCore::Diplomacy::Action::SetDenounced::Create(0, 0, false), p) &&
          !GameCore::Diplomacy::Action::SetDenounced::IsValid(GameCore::Diplomacy::Action::SetDenounced::Create(0, 5, false), p), "directional validity");
    std::string trace;
    p.denounced = [&](Int from, Int to) {
        Check(f.players[from].GetDenouncedTurn(to) == f.context.turn, "turn before denouncement signal");
        trace += 's';
    };
    r.effects.report = [&](Id event, Int, Int, Int) { if (event == 0x7989583f) trace += 'g'; };
    f.players[1].SetHasDenounced(0, false, p);
    Check(trace == "sg" && r.GetGrievanceScore(0, 1) == 15, "false still stamps and grants grievances");
    GameCore::Diplomacy::Action::SetDenounced::Process(GameCore::Diplomacy::Action::SetDenounced::Create(1, 1, true), m, p);
    GameCore::Diplomacy::Action::SetDenounced::Process(GameCore::Diplomacy::Action::SetDenounced::Create(1, 0, true, &info), m, p);
    Check(trace == "sgsg" && m.open.front().pending.front()->GetAiInformation() == info &&
          r.grievance_log.size() == 2, "same-player no-op, state before human announcement");
    m.AbandonSession(1, -1);
    auto& session = m.open.emplace_back(0, 1);
    auto announce = GameCore::Diplomacy::Statement::Denounce::Create(0, 1, &info);
    announce.session = 1;
    announce.response = initial;
    auto broadcast = m.broadcast_action;
    m.broadcast_action = [&](const Simulation::Diplomacy::ActionValue& a, Id flags) {
        Check(flags == 1 && a.GetAiState() == info && session.pending.empty(), "send before reply");
        broadcast(a, flags);
    };
    GameCore::Diplomacy::Statement::Denounce::Process(announce, &session, m, p);
    Check(session.pending.size() == 1 && session.pending.front()->from == 1 &&
          !session.pending.front()->response && !f.players[0].HasDenounced(1), "deferred denouncement");
    f.context.turn = 21;
    f.queue.ProcessMessages();
    Check(f.players[0].GetDenouncedTurn(1) == 21 && trace == "sgsgsg" &&
          r.GetGrievanceScore(0, 1) == 15, "queued action uses delivery turn and opposite grievance direction");
    auto disabled = GameCore::Diplomacy::Action::SetDenounced::Create(1, 0, false);
    m.AbandonSession(1, -1);
    GameCore::Diplomacy::Action::SetDenounced::Process(disabled, m, p);
    Check(m.open.empty() && trace == "sgsgsgsg", "disabled action still calls setter without a session");
}

constexpr Id warning_kind = 0xbdc2fdab, promise_kind = 0xfadf5055;
constexpr Id pledge_warning = 0xfd477c47, pledge = 0x9c55a0d8;

struct PromiseGame : ProposalGame {
    GameCore::Player::Congress congress[2];
    PromiseGame() {
        effects.promise_rules = {{22, 2, 0}, {promise_kind, 8, 12}, {promise_kind, 100, 3}, {pledge, 5, 0}};
        for (Int id : {0, 1}) {
            congress[id].id = id;
            congress[id].favor = players[id].favor = 20;
            effects.congress[id] = &congress[id];
        }
    }
};

void TestPromises() {
    PromiseGame f;
    auto& m = f.game;
    auto& p = f.effects;
    auto& sender = f.players[1];
    sender.blackboard.ChangeNoPromisesOn(0, INT32_MIN);
    sender.blackboard.ChangeNoPromisesOn(0, INT32_MIN);
    sender.blackboard.ChangeNoPledgesOn(0, -1);
    Check(sender.blackboard.no_promises[0] == 0 && sender.blackboard.no_pledges[0] == -1, "signed counter changes wrap");
    sender.RecordLastPromiseData(0, pledge, -3);
    sender.AddPromiseData(0, 123, 11, false, p);
    sender.promises[0][123].reported = true;
    sender.AddPromiseData(0, 123, 12, true, p);
    Check(sender.last_promises[0][pledge].turn == -3 && sender.last_promises[0][123].turn == 12 &&
          sender.promises[0][123].refused && sender.promises[0][123].reported &&
          f.congress[1].favor == 20, "unmapped promise still records and refreshes in place");
    std::string trace;
    p.make_promise = [&](Int from, Int to, Id kind) {
        Check(from == 1 && to == 0 && kind == promise_kind, "external promise side effect");
        trace += 'm';
    };
    p.log_promise = [&](Int, Int, Id, bool refused) { trace += refused ? 'r' : 'a'; };
    f.congress[0].favor_changed = [&](Int id, Int delta, Int reason) {
        Check(id == 0 && reason == 10 && delta == 8 &&
              sender.promises[0].at(promise_kind).turn == 17 &&
              !sender.last_promises[0].contains(promise_kind), "favor between the two promise records");
        trace += 'f';
    };
    auto action = GameCore::Diplomacy::Action::SetPromise::Create(1, 0, promise_kind, 17, false);
    Check(action.parameter == Int(promise_kind) && action.subtype == promise_kind &&
          action.duration == 17 && !action.enabled && CreateAction(GameCore::Messages::DiplomacyAction{action}.fields) == action,
          "signed promise and separate unsigned subtype survive message");
    GameCore::Diplomacy::Action::SetPromise::Process(action, m, p);
    Check(trace == "maf" && f.congress[0].favor == 28 && f.players[0].favor == 28 &&
          sender.last_promises[0].at(promise_kind).turn == 17, "accepted promise pays target");
    action.enabled = true;
    action.duration = 18;
    GameCore::Diplomacy::Action::SetPromise::Process(action, m, p);
    Check(trace == "mafr" && sender.blackboard.no_promises[0] == 1 && f.congress[1].favor == 28 &&
          f.relations.GetGrievanceScore(1, 0) == 12 && sender.promises[0][promise_kind].turn == 18 &&
          f.relations.grievance_log.back().turn == 19, "refusal refunds and applies current-turn grievances");
    GameCore::Diplomacy::Action::SetPromise::Process(GameCore::Diplomacy::Action::SetPromise::Create(1, 0, pledge, 21, true), m, p);
    Check(sender.blackboard.no_pledges[0] == 0 && trace == "mafr" && f.congress[1].favor == 33,
          "pledge has separate counter and no refusal log");
    GameCore::Diplomacy::Action::SetPromise::Process(GameCore::Diplomacy::Action::SetPromise::Create(1, 1, promise_kind, 1, true), m, p);
    GameCore::Diplomacy::Action::SetPromise::Process(GameCore::Diplomacy::Action::SetPromise::Create(1, 0, UINT32_MAX, 1, true), m, p);
    Check(!sender.promises.contains(1) && !sender.promises[0].contains(UINT32_MAX),
          "self and invalid promises do nothing");
}

void TestWarnings() {
    constexpr Id negative = 0x164480cd, decline_close = 0x355c730d;
    for (Int answer : {1, 12}) {
        PromiseGame f;
        auto& m = f.game;
        auto& s = m.open.emplace_back(0, 1);
        auto warning = GameCore::Diplomacy::Statement::Warning::Create(warning_kind, 0, 1);
        warning.initiator = 0;
        warning.session = 1;
        warning.response = initial;
        f.effects.response = [&](const Simulation::Diplomacy::ActionValue& a, Int from) {
            Check(a.type == GameCore::Diplomacy::Action::SetPromise::action_type && a.from == 0 && a.to == 1 && from == 0 &&
                  !a.enabled && a.duration == 19 && f.congress[0].favor == 12, "cost precedes choice");
            return answer;
        };
        const auto send = m.broadcast_action;
        m.broadcast_action = [&](const Simulation::Diplomacy::ActionValue& a, Id flags) {
            Check(s.pending.size() == 1 && a.enabled == (answer != 1) && flags == 1 &&
                  s.pending.front()->response == (answer == 1 ? positive : negative),
                  "reply queued before promise action");
            send(a, flags);
        };
        GameCore::Diplomacy::Statement::Warning::Process(warning, &s, m, f.effects);
        f.queue.ProcessMessages();
        Check(f.players[0].promises[1].at(promise_kind).refused == (answer != 1) &&
              f.congress[0].favor == (answer == 1 ? 12 : 20) && f.congress[1].favor == (answer == 1 ? 28 : 20) &&
              f.relations.GetGrievanceScore(0, 1) == (answer == 1 ? 0 : 12),
              "warning choices reach shared Congress and grievances");
    }
    for (Id choice : {positive, negative, decline_close, 7u}) {
        PromiseGame f;
        auto& m = f.game;
        auto& s = m.open.emplace_back(1, 0);
        auto warning = GameCore::Diplomacy::Statement::Warning::Create(warning_kind, 1, 0);
        warning.initiator = 1;
        warning.session = 1;
        warning.response = initial;
        int reports = 0;
        f.world.report_statement = [&](Id, const Fields&) { ++reports; };
        m.Dispatch(warning, &s);
        Check(reports == 1 && f.congress[1].favor == 12, "human target reported after debit");
        auto reply_owner = warning.MakeResponse(choice);
        auto& reply = *reply_owner;
        std::string order;
        m.broadcast_action = [&](const Simulation::Diplomacy::ActionValue& a, Id flags) {
            Check(a.from == 1 && a.to == 0 && a.enabled == (choice != positive) && flags == 3 &&
                  f.players[1].blackboard.no_promises[0] == Int(choice == negative), "reversed transport authority");
            order += s.pending.empty() ? 'a' : 'r';
            m.Dispatch(a);
        };
        m.broadcast_command = [&](Id, Id command, Int) {
            Check(command == close_command, "expected close");
            order += 'c';
        };
        GameCore::Diplomacy::Statement::Warning::Process(reply, &s, m, f.effects);
        if (choice == 7) Check(order.empty() && s.pending.empty(), "unknown response ignored");
        if (choice == positive) Check(order == "r" && s.pending.front()->subtype == positive &&
                                      f.congress[0].favor == 28, "positive acknowledgment first");
        if (choice == negative) Check(order == "a" && s.pending.front()->subtype == negative &&
                                      f.players[1].blackboard.no_promises[0] == 2, "both refusal increments");
        if (choice == decline_close) Check(order == "ac" && s.pending.empty(), "action before close");
    }
    PromiseGame f;
    auto& m = f.game;
    auto& s = m.open.emplace_back(1, 0);
    m.broadcast_statement = {};
    auto pledge_reply = GameCore::Diplomacy::Statement::Warning::Create(pledge_warning, 0, 1);
    pledge_reply.session = 1;
    pledge_reply.initiator = 1;
    pledge_reply.response = negative;
    GameCore::Diplomacy::Statement::Warning::Process(pledge_reply, &s, m, f.effects);
    Check(s.pending.size() == 1 && s.pending.front()->type == 0xeabd49ad &&
          s.pending.front()->response == initial && s.pending.front()->initiator == 0 &&
          !f.queue.HasPendingMessages(), "pledge refusal creates a declaration instead of a promise");
    int closes = 0;
    m.broadcast_command = [&](Id, Id, Int) { ++closes; };
    m.players[1].ai = false;
    GameCore::Diplomacy::Statement::Warning::Process(pledge_reply, &s, m, f.effects);
    pledge_reply.initiator = 0;
    GameCore::Diplomacy::Statement::Warning::Process(pledge_reply, &s, m, f.effects);
    Check(closes == 2, "human initiator closes either reply direction");
}

void TestProposalValidity() {
    ProposalGame f;
    auto& p = f.effects;
    auto d = GameCore::Diplomacy::Action::SetDelegation::CreateAction(1, 0, true);
    auto b = GameCore::Diplomacy::Action::SetOpenBorders::CreateAction(1, 0, true);
    auto a = GameCore::Diplomacy::Action::RenewAlliance::CreateAction(1, 0, true);
    auto friend_request = GameCore::Diplomacy::Action::SetFriend::CreateAction(1, 0, true, false);
    Check(p.ValidEmbassy() && p.ValidAllied() && p.ValidDelegation(d) && p.ValidOpenBorders(b) &&
          !p.ValidRenewal(a), "peaceful pair without an alliance");
    Check(!p.ValidDelegation(GameCore::Diplomacy::Action::SetDelegation::CreateAction(1, 1, false)) &&
          !p.ValidOpenBorders(GameCore::Diplomacy::Action::SetOpenBorders::CreateAction(-1, 0, false)) &&
          !p.ValidRenewal(GameCore::Diplomacy::Action::RenewAlliance::CreateAction(2, 0, false)) &&
          !p.ValidFriend(GameCore::Diplomacy::Action::SetFriend::CreateAction(0, 0, false, false)), "invalid endpoints even on removal");
    f.relations.war_types.at(f.relations.index(1, 0)) = 0;
    Check(!p.ValidDelegation(d) && !p.ValidOpenBorders(b), "war invalidates access");
    Check(f.game.RequestSession(GameCore::Diplomacy::Statement::Delegation::Create(1, 0)), "add pending delegation");
    f.game.ValidatePending(1);
    Check(f.game.open.empty(), "pending proposal uses its embedded action for validation");
    d.enabled = b.enabled = a.enabled = friend_request.enabled = false;
    Check(p.ValidDelegation(d) && p.ValidOpenBorders(b) && p.ValidRenewal(a) &&
          p.ValidFriend(friend_request), "disabled actions skip policy and war checks");
    std::vector<Id> validations;
    p.valid_action = [&](Int from, Id type, Int to) {
        Check(from == 1 && to == 0, "validation endpoints");
        validations.push_back(type);
        return type != 7;
    };
    a.enabled = friend_request.enabled = true;
    f.relations.SetIsAllied(0, 1, 3, 9);
    Check(!p.ValidRenewal(a), "missing alliance definition");
    p.alliance_actions[3] = {std::nullopt};
    Check(!p.ValidRenewal(a), "no resolved alliance action");
    p.alliance_actions[3] = {std::nullopt, 7, 8};
    Check(!p.ValidRenewal(a) && p.ValidFriend(friend_request) &&
          validations == std::vector<Id>{7, 0xe6955567}, "first resolved action and friendship hash");

    GameCore::Reporting::Notification::PlayerNotifications notices;
    notices.records.push_back({.type=0xe661da67, .id=9});
    auto& receiver = f.game.players[0];
    receiver.notifications = &notices;
    receiver.notices[9] = {-1, UINT32_MAX};
    auto s = GameCore::Diplomacy::Statement::Delegation::Create(1, 0);
    s.response = initial;
    receiver.notice_statements[9] = GameCore::Messages::DiplomacyStatement{s}.fields;
    Check(f.game.HasPendingNotificationForAction(0x1ec6b6b0, 0, 1), "delegation notice action");
    receiver.notice_statements[9] = GameCore::Messages::DiplomacyStatement{*s.MakeResponse(positive)}.fields;
    Check(!f.game.HasPendingNotificationForAction(0x1ec6b6b0, 0, 1), "response no longer blocks");
}

void TestProposalActions() {
    ProposalGame f;
    auto& p = f.effects;
    auto& m = f.game;
    auto& r = f.relations;
    std::vector<Int> results;
    p.result = [&](const Simulation::Diplomacy::ActionValue&, Int other, Int value) {
        Check(other == 0, "sender result addresses recipient");
        results.push_back(value);
    };
    auto d = GameCore::Diplomacy::Action::SetDelegation::CreateAction(1, 0, true);
    d.flags = 1;
    f.treasury[1].SetGoldBalance(25 * 256 - 1);
    p.SetDelegation(d, m);
    Check(results == std::vector<Int>{1} && !f.players[1].HasDelegationAt(0) &&
          !f.treasury[0].GetGoldBalance(), "one Q8 step short, success result without transfer");
    auto b = GameCore::Diplomacy::Action::SetOpenBorders::CreateAction(1, 0, true);
    auto e = GameCore::Diplomacy::Action::SetEmbassy::CreateAction(1, 0, true);
    b.flags = e.flags = 1;
    f.treasury[1].SetGoldBalance(58 * 256);
    std::string order;
    f.treasury[1].gold_report = [&](Int) { order += 'd'; };
    f.treasury[0].gold_report = [&](Int) { order += 'c'; };
    f.world.embassy = [&](Int, Int, bool value) { order += value ? 'e' : 'x'; };
    f.context.recheck_visibility = [&](Int, Int) { order += 'v'; };
    p.SetEmbassy(e, m);
    Check(f.players[1].HasEmbassyAt(0) && !f.players[0].HasEmbassyAt(1) &&
          f.treasury[0].GetGoldBalance() == 50 * 256 && order == "devc", "paid embassy order");
    e.enabled = false;
    p.SetEmbassy(e, m);
    Check(!f.players[1].HasEmbassyAt(0) && order == "devcxv", "embassy removal rechecks visibility");
    order.clear();
    r.effects.signal = [&](RelationSignal type, Int, Int, Int open) {
        if (type == RelationSignal::borders) order += open ? 'b' : 'x';
    };
    p.SetOpenBorders(b, m);
    Check(f.players[1].open_borders_from[0] == 1 && !f.players[0].open_borders_from[1] &&
          !f.treasury[1].GetGoldBalance() && f.treasury[0].GetGoldBalance() == 58 * 256 &&
          order == "dbc", "affordable at exact cost, directional open borders");
    b.enabled = false;
    p.SetOpenBorders(b, m);
    Check(!f.players[1].open_borders_from[0] && f.players[1].borders_closed_turn[0] == 19 &&
          order == "dbcx" && results.size() == 3, "removals skip result callbacks");
    p.SetAllied();
    m.Dispatch(GameCore::Diplomacy::Action::SetAllied::CreateAction(1, 0, true));
    Check(!r.IsAllied(0, 1) && m.open.empty(), "SetAllied process is empty");
    r.SetIsAllied(0, 1, 3, 8);
    f.players[1].RenewAlliance(0, r, 12);
    Check(r.GetDeclaredAllianceTurn(1, 0) == 12, "reset alliance age");
    auto renewal = GameCore::Diplomacy::Action::RenewAlliance::CreateAction(1, 0, true);
    renewal.flags = 1;
    p.Renew(renewal, m);
    Check(r.GetDeclaredAllianceTurn(1, 0) == 19 && results.size() == 4, "renewed on current turn");
    renewal.enabled = false;
    f.context.turn = 21;
    p.Renew(renewal, m);
    Check(r.GetDeclaredAllianceTurn(1, 0) == 19 && results.size() == 4, "disabled renewal is inert");

    std::vector<std::pair<Id, Int>> reports;
    r.effects.report = [&](Id event, Int from, Int to, Int value) {
        Check(from != to && (event != 0x04d49a86 || value == -1), "friendship report arguments");
        reports.emplace_back(event, from);
    };
    f.players[1].SetHasDeclaredFriendship(0, false, r, 17);
    Check(reports.size() == 1 && !r.HasDeclaredFriendship(0, 1), "disable reports relation only");
    reports.clear();
    auto friendship = GameCore::Diplomacy::Action::SetFriend::CreateAction(1, 0, true, true);
    friendship.flags = 1;
    p.SetFriend(friendship, m);
    Check(results.back() == 12 && reports.empty(), "ignored friendship result");
    friendship.alternate = false;
    p.SetFriend(friendship, m);
    Check(r.HasDeclaredFriendship(1, 0) && r.GetDeclaredFriendshipTurn(1, 0) == 21 &&
          reports == std::vector<std::pair<Id, Int>>{{0x8654469f, 1}, {0x04d49a86, 1},
                                                     {0x8654469f, 0}, {0x04d49a86, 0}},
          "both directions signal and report in sender order");
    friendship.enabled = false;
    p.SetFriend(friendship, m);
    Check(!r.HasDeclaredFriendship(0, 1) && reports.size() == 6 && results.size() == 6,
          "negative friendship clears both sides without sender result");

    for (auto action : {GameCore::Diplomacy::Action::SetFriend::CreateAction(1, 0, true, false), GameCore::Diplomacy::Action::SetEmbassy::CreateAction(1, 0, true),
                        GameCore::Diplomacy::Action::RenewAlliance::CreateAction(1, 0, true), GameCore::Diplomacy::Action::SetOpenBorders::CreateAction(1, 0, true)}) {
        m.Dispatch(action);
        Check(m.open.size() == 1 && m.open.front().pending.front()->proposed_action == action,
              "human recipient gets a pending proposal");
        m.AbandonSession(1, -1);
    }
}

std::uint64_t Fingerprint(std::string_view bytes) {
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : bytes) hash = (hash ^ c) * 1099511628211ull;
    return hash;
}

// Packet and RNG fingerprints from native-human-positive-3, native-human-negative-2
// and native-human-exit-2. Ignore is a separate synthetic response case.
void TestQueuedDelegation() {
    for (Id reply : {positive, 0x164480cdu, 0x8fb405fdu, close_command}) {
        ProposalGame f;
        auto& m = f.game;
        MapSetup setup;
        GameCore::Configuration::Game::Instance config;
        config.slots[0].level = init::major;
        GameCore::Random random, terrain;
        random.SetSynchronous(true);
        random.seed = 0xb3d48262;
        random.calls = 601;
        random.resets = 0;
        const auto rng = [&] {
            std::ostringstream out;
            random.Write(out);
            return Fingerprint(out.str());
        };
        Check(rng() == 0x7ac305647ebf7ec3ull, "archived initial gameplay RNG");
        init::Initializer game{config, f.turns, random, terrain, setup};
        Simulation::Contact::Manager contacts{game, f.relations, m, 0};
        contacts.sources.push_back({.index=6, .delegate=true});
        f.world.contacts = &contacts;
        f.treasury[1].SetGoldBalance(50 * 256);
        f.treasury[0].SetGoldBalance(10 * 256);
        const auto request = GameCore::Diplomacy::Action::SetDelegation::CreateAction(1, 0, true);
        std::string order;
        f.world.report_statement = [&](Id event, const Fields& fields) {
            const auto source = CreateNoticeStatement(fields);
            const auto& s = *source;
            Check(event == 0xfc731e25 && s.proposed_action == request, "reported proposal and acknowledgment");
            order += s.response == initial ? 'i' : 'a';
        };
        auto command = Encode(GameCore::Messages::DiplomacyAction{request});
        Check(Fingerprint(command) == 0x3d2b999458f90af3ull, "archived initial delegation packet");
        f.queue.QueueMessage(1, command);
        f.queue.ProcessMessages();
        auto* session = m.GetActiveSession();
        Check(session && session->history.size() == 1 && session->history.front()->proposed_action == request &&
              order == "i" && f.turns.players[0].turn_updates == 1 && f.treasury[0].GetGoldBalance() == 10 * 256,
              "initial action waits for the human");
        f.world.delegation = [&](Int from, Int to, bool value) {
            Check(from == 1 && to == 0 && f.players[1].delegation[0] == value, "delegation stored before event");
            order += value ? 'm' : 'x';
        };
        f.treasury[1].gold_report = [&](Int) { order += 'd'; };
        f.treasury[0].gold_report = [&](Int) {
            Check(f.players[1].GetVisibilityOn(0) == 1 && f.players[1].GetVisibilitySource(0) == 6,
                  "visibility before recipient credit");
            order += 'c';
        };
        f.effects.result = [&](const Simulation::Diplomacy::ActionValue& a, Int other, Int result) {
            Check(a.from == 1 && a.to == 0 && a.flags == 3 && other == 0 && result == 1,
                  "override transport authority preserves action direction");
            order += 'r';
        };
        if (reply != close_command) {
            const auto send = m.broadcast_action;
            m.broadcast_action = [&, send](Simulation::Diplomacy::ActionValue action, Id flags) {
                Check(Fingerprint(Encode(GameCore::Messages::DiplomacyAction{action})) == 0x8e6407dc5e76c70cull,
                      "archived embedded delegation packet");
                Check((reply == positive) == session->pending.empty(), "refusal queues acknowledgment first");
                send(action, flags);
            };
            Check(m.AddResponse(1, 0, reply) && !session->pending.front()->proposed_action,
                  "response creation leaves the proposal in history");
            if (reply != 0x8fb405fd) {
                const auto packet = Encode(GameCore::Messages::DiplomacyStatement{*session->pending.front()});
                Check(Fingerprint(packet) == (reply == positive ? 0x89fcaab93a60395aull : 0xdcd1e789b7701525ull),
                      "archived response packet");
            }
            f.queue.ProcessMessages();
            Check(order == "iadmcr" && session->history.size() == 3 &&
                  session->history.front()->proposed_action == request &&
                  !(*std::next(session->history.begin()))->proposed_action &&
                  !session->history.back()->proposed_action && session->history.back()->response == reply &&
                  session->history.back()->subtype == (reply == positive ? 0xc20ef7ff : 0x374a9ab5) &&
                  f.treasury[1].GetGoldBalance() == 25 * 256 && f.treasury[0].GetGoldBalance() == 35 * 256 &&
                  f.turns.players[0].turn_updates == 2, "even refusal sends the delegation command");
        }
        const auto close = m.broadcast_command;
        m.broadcast_command = [&](Id id, Id operation, Int actor) {
            Check(Fingerprint(Encode(GameCore::Messages::DiplomacySession{id, operation, actor})) == 0xeaec776630c63960ull,
                  "archived close packet");
            close(id, operation, actor);
        };
        Check(m.CloseSession(1), "external exit");
        f.queue.ProcessMessages();
        Check(m.open.empty() && m.closed.size() == 1 && rng() == 0x7ac305647ebf7ec3ull && !terrain.calls &&
              f.players[1].HasDelegationAt(0) == (reply != close_command) &&
              f.turns.players[0].turn_updates == (reply == close_command ? 1u : 2u),
              "closed ownership, delegation, mandatory updates and unchanged RNG");
        if (reply == close_command) {
            Check(order == "i" && f.treasury[0].GetGoldBalance() == 10 * 256 && session->history.size() == 1,
                  "initial exit sends no action");
        } else {
            f.effects.SetDelegation(GameCore::Diplomacy::Action::SetDelegation::CreateAction(1, 0, false), m);
            Check(order == "iadmcrx" && !f.players[1].GetVisibilityOn(0) &&
                  !f.players[1].HasDelegationAt(0), "delegation removal updates visibility without a transfer");
        }
    }
}

void TestExternalProposals() {
    {
        ProposalGame f;
        auto& m = f.game;
        auto order = GameCore::Diplomacy::Action::SetDelegation::CreateAction(0, 1, true);
        f.treasury[0].SetGoldBalance(25 * 256);
        bool missing = false;
        try {
            m.Dispatch(order);
        } catch (const std::logic_error&) { missing = true; }
        Check(missing && !f.players[0].HasDelegationAt(1) && f.treasury[0].GetGoldBalance() == 25 * 256,
              "no implicit choice for an external recipient");
        f.effects.response = [](const Simulation::Diplomacy::ActionValue&, Int) { return 2; };
        Check(m.SendAction(order), "externally ordered delegation");
        f.queue.ProcessMessages();
        Check(m.open.empty() && !f.players[0].HasDelegationAt(1) && !f.treasury[1].GetGoldBalance() &&
              f.turns.players[0].turn_updates == 1, "refusal leaves access and gold unchanged");
        f.effects.response = [](const Simulation::Diplomacy::ActionValue&, Int) { return 1; };
        Check(m.SendAction(order), "retry delegation");
        f.queue.ProcessMessages();
        Check(m.open.empty() && f.players[0].HasDelegationAt(1) && f.treasury[1].GetGoldBalance() == 25 * 256 &&
              f.turns.players[0].turn_updates == 2, "external acceptance applies one payment");
    }
    for (Id reply : {positive, 0x164480cdu}) {
        ProposalGame f;
        auto& m = f.game;
        m.players[1].ai = false;
        f.turns.players[1].human = true;
        f.treasury[1].SetGoldBalance(25 * 256);
        auto action = GameCore::Diplomacy::Action::SetDelegation::CreateAction(1, 0, true);
        f.queue.QueueMessage(1, Encode(GameCore::Messages::DiplomacyAction{action}));
        f.queue.ProcessMessages();
        auto& session = m.open.front();
        Check(session.history.empty() && session.pending.front()->proposed_action == action,
              "wait for remote human statement");
        f.queue.QueueMessage(1, Encode(GameCore::Messages::DiplomacyStatement{*session.pending.front()}));
        f.queue.ProcessMessages();
        Check(m.AddResponse(1, 0, reply), "explicit response");
        f.queue.ProcessMessages();
        Check(m.open.empty() && session.history.size() == 2 &&
              f.players[1].HasDelegationAt(0) == (reply == positive) &&
              f.treasury[0].GetGoldBalance() == (reply == positive ? 25 * 256 : 0),
              "only positive sends the action for a human initiator");
    }
    for (Int answer : {1, 2}) {
        ProposalGame f;
        auto& m = f.game;
        f.treasury[0].SetGoldBalance(25 * 256);
        std::vector<Id> decisions;
        f.effects.response = [&](const Simulation::Diplomacy::ActionValue& a, Int sender) {
            Check(a.from == 0 && a.to == 1 && sender == 0, "external response endpoints");
            decisions.push_back(a.flags);
            return answer;
        };
        Check(m.RequestSession(GameCore::Diplomacy::Statement::Delegation::Create(0, 1)), "send proposal to external controller");
        f.queue.ProcessMessages();
        Check(decisions == (answer == 1 ? std::vector<Id>{0, 1} : std::vector<Id>{0}) &&
              f.players[0].HasDelegationAt(1) == (answer == 1) &&
              m.open.front().history.back()->response == (answer == 1 ? positive : 0x164480cd),
              "statement and action decisions supplied at their individual call sites");
    }
}

void TestMeetings() {
    Game f;
    auto& m = f.game;
    MapSetup setup;
    GameCore::Configuration::Game::Instance config;
    GameCore::Random random, terrain;
    Simulation::Map::LiveCityMap grid(7, 5, false, false);
    init::Initializer game{config, f.turns, random, terrain, setup, &grid};
    game.lists.ever_alive = game.lists.alive = game.allocation = {0, 1};
    GameCore::Map::Player::Visibility::Manager sight(game);
    sight.Initialize(7, 5, false, false);
    GameCore::Player::Diplomacy a, b;
    std::vector<Int> lookups;
    std::vector<Id> reports;
    MeetingEffects meetings{grid, sight, {{0, &a}, {1, &b}}, [&](Int id) -> std::optional<Int> {
        Check(a.HadFriendlyMeeting(1) && b.HadFriendlyMeeting(0), "both flags before capitals");
        lookups.push_back(id);
        return id ? 26 : 8;
    }};
    m.meetings = &meetings;
    meetings.report = [&](Id event, const Fields& fields) {
        Check(event == 0xfc731e25 && !std::get<bool>(fields[11].second), "report after history");
        reports.push_back(std::get<Id>(fields[12].second));
    };
    Check(m.RequestSession(Statement::FirstMeeting{1, 0, neutral}), "opening contact");
    m.ProcessPending();
    Check(reports == std::vector<Id>{1} && m.AddResponse(1, 0, positive), "first choice");
    f.queue.ProcessMessages();
    auto* session = m.GetActiveSession();
    Check(session && session->history.size() == 3 && session->history.back()->type == exchange &&
          !session->history.back()->response && reports == std::vector<Id>{1, 3} &&
          !a.HadFriendlyMeeting(1), "exchange awaits caller");
    Check(m.AddResponse(1, 0, positive), "second choice");
    std::vector<Id> updates;
    f.queue.signal = [&](Id) { updates.push_back(f.turns.players[0].turn_updates); };
    m.report_closed = [&](Id) { Check(lookups.size() == 2, "result before close"); };
    f.queue.ProcessMessages();
    Check(m.closed.size() == 1 && m.closed.front().history.size() == 4 &&
          lookups == std::vector<Int>{0, 1} && updates == std::vector<Id>{0, 1, 1},
          "statement, result plus game update, close");
    Check(sight.GetVisibility(0).IsRevealed(26) && !sight.GetVisibility(0).IsVisible(26) &&
          sight.GetVisibility(1).IsRevealed(8) && !random.calls && !terrain.calls,
          "mutual radius reveal without current sight or RNG");
    a.SetHadFriendlyMeeting(1, false);
    b.SetHadFriendlyMeeting(0, false);
    GameCore::Diplomacy::Statement::FirstMeeting s{0, 1, 0x6622681e};
    s.hospitality_city = {0, 4};
    meetings.ProcessMeetingResult(s);
    Check(!a.HadFriendlyMeeting(1), "nonpositive has no gameplay result");
    s.response = positive;
    meetings.ProcessResult(Simulation::Diplomacy::ActionValue::CreateResult(s));
    Check(a.HadFriendlyMeeting(1) && !b.HadFriendlyMeeting(0) && sight.GetVisibility(0).IsRevealed(28),
          "visit benefits sender");
    s.type = 0x411e77e0;
    s.hospitality_city = {6, 4};
    meetings.ProcessMeetingResult(s);
    Check(b.HadFriendlyMeeting(0) && sight.GetVisibility(1).IsRevealed(34), "hospitality benefits recipient");
    auto& open = m.open.emplace_back(GameCore::Diplomacy::Session::Instance{1, 0});
    std::vector<Id> sent;
    m.broadcast_action = [&](Simulation::Diplomacy::ActionValue a, Id) { sent.push_back(a.type); };
    meetings.SendResultAction(s, m);
    meetings.ProcessMeeting(s, &open, m);
    Check(sent == std::vector<Id>{statement_result, statement_result} &&
          open.pending.back()->subtype == positive, "result and positive acknowledgement");
    s.type = 0x6c01793e;
    meetings.ProcessMeeting(s, &open, m);
    Check(open.pending.back()->type == 0x6622681e && open.pending.back()->hospitality_city == s.hospitality_city,
          "invitation response copies hospitality");
    m.players[1].ai = false;
    s.response = initial;
    ProcessBase(s, &open, m, meetings.report);
    Check(f.queue.HasPendingMessages(), "initial local statement to human queues close");
}
} // namespace

int main() {
    try {
        TestStreams();
        TestStatementFields();
        TestRegistry();
        TestDiplomacyLifetimes();
        TestOwnedPayloads();
        TestToggleVariants();
        TestActionFields();
        TestRequests();
        TestDelivery();
        TestQueuedPeace();
        TestRestore();
        TestMessageRegistry();
        TestSessionSetup();
        TestStockStatements();
        TestAnnouncements();
        TestDenouncement();
        TestPromises();
        TestWarnings();
        TestProposalValidity();
        TestProposalActions();
        TestQueuedDelegation();
        TestExternalProposals();
        TestMeetings();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2919330 Defeat::GetNotificationText

// XP2 test 0x2919820 Denounce::GetNotificationText

// XP2 test 0x291a180 FirstMeeting::GetNotificationText

// XP2 test 0x291a5c0 Greeting::GetNotificationText

// XP2 test 0x291c0a0 Response::GetNotificationText

// XP2 test 0x291c7d0 Warning::GetNotificationText

// XP2 test 0x2d22440 DiplomacyAction::DebugPrintBody

// XP2 test 0x2d22c30 DiplomacySession::DebugPrintBody

// XP2 test 0x2d22fb0 DiplomacyStatement::DebugPrintBody
