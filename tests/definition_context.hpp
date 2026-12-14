#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/yield.hpp"
#include "c6/deals/deals.hpp"
#include "c6/initialization/game_stream.hpp"
#include "c6/messages/messages.hpp"
#include "c6/plot_yield/plot_yield.hpp"

namespace c6::test {

struct DefinitionContext : initialization::Effects, TurnEffects {
    void Run(initialization::Step, int, int) override { throw 1; }
    bool AIActive() const override { throw 1; }
    std::uint32_t ComponentCount() const override { throw 1; }
    int EngineLocalPlayer() const override { throw 1; }
    int HistoricalAgenda(int) const override { throw 1; }
    void SelectRandomAgendas(const initialization::RandomAgenda&, int) override { throw 1; }
    initialization::Script ResolveScriptPath() override { throw 1; }
    bool GenerateRandomMap() override { throw 1; }
    bool AssignStartingPositions() override { throw 1; }
    void ReportError(initialization::Error, std::uint32_t) override { throw 1; }

    void BeginPlayerTurn(std::int32_t) override { throw 1; }
    void BeginWorldTurn(std::int32_t) override { throw 1; }
    void BeginPhase(std::int32_t) override { throw 1; }
    void DoTurnActivate(std::int32_t, bool) override { throw 1; }
    void DoTurn(std::int32_t) override { throw 1; }
    void DoInactiveAITurn(std::int32_t) override { throw 1; }
    void ReportTurn(TurnReport) override { throw 1; }
    std::int32_t EndTurnBlockingState(std::int32_t, bool) override { throw 1; }
    bool IsDoneTurn(std::int32_t) override { throw 1; }
    void DoSetTurnComplete(std::int32_t, std::uint32_t) override { throw 1; }
    bool DoAutomation(std::int32_t) override { throw 1; }
    void DoTurnDeactivate(std::int32_t) override { throw 1; }
    void EndPhase(std::int32_t) override { throw 1; }
    void EndPlayerTurn(std::int32_t) override { throw 1; }
    void StartEndTurnTimer() override { throw 1; }
    double EndTurnSeconds() const override { throw 1; }
    void ReportRound(RoundReport) override { throw 1; }
    void BroadcastGameTurnComplete(GameTurnComplete) override { throw 1; }
    void EndWorldTurn(std::int32_t) override { throw 1; }
    bool TestAutoPlayEndTurn() override { throw 1; }
    void ProcessPendingDiplomacy() override { throw 1; }

    initialization::Configuration config;
    Processor processor;
    Random gameplay, map;
    initialization::Initializer game{config, processor, gameplay, map, *this};
    messages::PauseState pause;
    deals::Context deal_context{};
    deals::Manager deals{deal_context};
    initialization::GameStream stream{game, *this, pause, deals};
    initialization::ContextStream context{stream};

    DefinitionContext() { GameCore::Context::Globals::ms_pkCurrentContext = &context; }
    ~DefinitionContext() override { GameCore::Context::Globals::ms_pkCurrentContext = nullptr; }
};

} // namespace c6::test
