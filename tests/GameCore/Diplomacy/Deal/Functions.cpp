#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Functions.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/Factory.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Simulation/TurnEffects.hpp"

#include <stdexcept>
#include <string>

namespace {

void Check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct StubEffects : Simulation::TurnEffects {
    void BeginPlayerTurn(Simulation::DealMessages::Int) override {}
    void BeginWorldTurn(Simulation::DealMessages::Int) override {}
    void BeginPhase(Simulation::DealMessages::Int) override {}
    void DoTurnActivate(Simulation::DealMessages::Int, bool) override {}
    void DoTurn(Simulation::DealMessages::Int) override {}
    void DoInactiveAITurn(Simulation::DealMessages::Int) override {}
    void ReportTurn(Simulation::TurnReport) override {}
    Simulation::DealMessages::Int EndTurnBlockingState(Simulation::DealMessages::Int, bool) override { return -1; }
    bool IsDoneTurn(Simulation::DealMessages::Int) override { return false; }
    void DoSetTurnComplete(Simulation::DealMessages::Int, Simulation::DealMessages::Id) override {}
    bool DoAutomation(Simulation::DealMessages::Int) override { return false; }
    void DoTurnDeactivate(Simulation::DealMessages::Int) override {}
    void EndPhase(Simulation::DealMessages::Int) override {}
    void EndPlayerTurn(Simulation::DealMessages::Int) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(Simulation::RoundReport) override {}
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Simulation::DealMessages::Int) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

struct DealTestHarness {
    GameCore::Player::Treasury first{0}, second{1};
    Simulation::TreasuryInputs treasury_a, treasury_b;
    std::vector<std::optional<GameCore::Definition::Resource_Consumption>> rules{std::nullopt};
    GameCore::Player::Resources res_a{Simulation::Economic{100}, rules};
    GameCore::Player::Resources res_b{Simulation::Economic{100}, rules};
    GameCore::AI::ValueManager definitions{{0, 1, 2, 3, 4, 5}};
    Simulation::Deals::Context context;
    GameCore::Diplomacy::Deal::Manager deals{context};
    GameCore::Diplomacy::Manager sessions;
    GameCore::Phase::Processor turns;
    StubEffects effects;
    Simulation::Messages::Manager queue;
    GameCore::Exports::Context messages{queue, turns, effects};
    Simulation::DealMessages::Requests requests{messages, sessions, deals};
    int created = 0;

    DealTestHarness() {
        context.players.emplace(0, Simulation::Deals::Player{first, treasury_a, res_a});
        context.players.emplace(1, Simulation::Deals::Player{second, treasury_b, res_b});
        context.definitions = &definitions;
        sessions.players[0].active = true;
        sessions.players[1].active = false;
        sessions.local_player = 0;
        turns.players[0] = turns.players[1] = {.valid = true, .alive = true, .human = true, .major = true};
        turns.BeginTurn(effects);
        queue.Initialize();
        Simulation::DealMessages::Bind(messages, sessions, deals);
        messages.broadcast = [](std::string_view) {};
        requests.statements.create = [&](Simulation::DealMessages::Id type,
                                         Simulation::DealMessages::Int from,
                                         Simulation::DealMessages::Int to,
                                         const GameCore::Diplomacy::Deal::Instance&,
                                         Simulation::DealMessages::Action,
                                         Simulation::DealMessages::Action) {
            ++created;
            return Simulation::Diplomacy::CreateStatement(type, from, to);
        };
    }
};

} // namespace

void diplomacy_deal_functions_tests() {
    DealTestHarness harness;

    // Missing working deal (invalid local_player) returns without mutating or sending.
    GameCore::Diplomacy::Deal::Test(harness.deals, harness.requests, 99);
    Check(harness.created == 0 && harness.sessions.pending_deals.empty(),
          "invalid working deal skips sending");

    // Pre-initialize: ClearItems wipes prior items and unregistered AddItem yields null cleanly.
    harness.deals.Uninitialize();
    auto* deal = harness.deals.GetWorkingDeal(Simulation::Deals::Direction::outgoing, 0, 1);
    Check(deal != nullptr, "working deal created");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*deal, 0, 1, 0, 25);
    Check(deal->items.size() == 1, "seeded working deal item");
    GameCore::Diplomacy::Deal::Test(harness.deals, harness.requests, 0);
    Check(deal->items.empty() && harness.created == 1 && harness.sessions.pending_deals.size() == 1,
          "unregistered creator clears old items and still submits working deal");

    // Initialized creator adds Gold (0x5eb0df7) with amount 100 and submits proposal.
    harness.deals.Initialize();
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*deal, 0, 1, 0, 7);
    GameCore::Diplomacy::Deal::Test(harness.deals, harness.requests, 0);
    Check(deal->items.size() == 1 &&
          deal->items.front()->GetType() == GameCore::Diplomacy::Deal::Item::Gold::type &&
          deal->items.front()->GetAmount() == 100 &&
          harness.created == 2 &&
          harness.sessions.pending_deals.size() == 2,
          "registered gold creator sets amount 100 and sends working deal");
}
