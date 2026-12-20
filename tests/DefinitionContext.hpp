#pragma once

#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace Simulation::Test {

struct DefinitionContext : Initialization::Effects, TurnEffects {
    void Run(Initialization::Step, int, int) override { throw 1; }
    bool AIActive() const override { throw 1; }
    std::uint32_t ComponentCount() const override { throw 1; }
    int EngineLocalPlayer() const override { throw 1; }
    int HistoricalAgenda(int) const override { throw 1; }
    void SelectRandomAgendas(const Initialization::RandomAgenda&, int) override { throw 1; }
    Initialization::Script ResolveScriptPath() override { throw 1; }
    bool GenerateRandomMap() override { throw 1; }
    bool AssignStartingPositions() override { throw 1; }
    void ReportError(Initialization::Error, std::uint32_t) override { throw 1; }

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
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override { throw 1; }
    void EndWorldTurn(std::int32_t) override { throw 1; }
    bool TestAutoPlayEndTurn() override { throw 1; }
    void ProcessPendingDiplomacy() override { throw 1; }

    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map;
    Initialization::Initializer game{config, processor, gameplay, map, *this};
    Messages::PauseState pause;
    Deals::Context deal_context{};
    GameCore::Diplomacy::Deal::Manager deals{deal_context};
    Initialization::GameStream stream{game, *this, pause, deals};
    GameCore::Context::Instance context{stream};

    explicit DefinitionContext(Initialization::Initializer& live) : stream{live, *this, pause, deals} {
        GameCore::Context::Globals::ms_pkCurrentContext = &context;
    }
    DefinitionContext() { GameCore::Context::Globals::ms_pkCurrentContext = &context; }
};

} // namespace Simulation::Test
