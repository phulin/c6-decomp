#pragma once

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Culture.hpp"

#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace Simulation::Test {

using ErasInt = Simulation::Eras::Int;
using ErasHash = Simulation::Eras::Hash;

// Score words at offsets 0x20 through 0x74 in XP2 order.
using EraScoreRow = GameCore::Game::Eras::PlayerScores;
inline constexpr std::array EraModifiers{
    &EraScoreRow::iEraScorePerTechBoost,
    &EraScoreRow::iEraScorePerCivicBoost,
    &EraScoreRow::iEraScorePerCurrentTech,
    &EraScoreRow::iEraScorePerCurrentCivic,
    &EraScoreRow::iEraScorePerCityReligionConversion,
    &EraScoreRow::iEraScorePerDistrictConstructed,
    &EraScoreRow::iEraScorePerNonBarbarianUnitKilled,
    &EraScoreRow::iEraScorePerCorpsKilled,
    &EraScoreRow::iEraScorePerArmyKilled,
    &EraScoreRow::iEraScorePerTradeRouteCompleted,
    &EraScoreRow::iEraScorePerContinentDiscovered,
    &EraScoreRow::iEraScorePerNaturalWonderDiscovered,
    &EraScoreRow::iEraScorePerNonBarbarianUnitSeaKilled,
    &EraScoreRow::iEraScorePerScienceBuildingConstructed,
    &EraScoreRow::iEraScorePerCultureBuildingConstructed,
    &EraScoreRow::iEraScorePerAerodromeBuildingConstructed,
    &EraScoreRow::iEraScorePerIndustrialBuildingConstructed,
    &EraScoreRow::iEraScorePerSpySuccessfulMission,
    &EraScoreRow::iEraScorePerArtifactExtracted,
    &EraScoreRow::iEraScorePerGreatPersonEarned,
    &EraScoreRow::iEraScorePerNonBarbarianUnitKilledByGDR,
    &EraScoreRow::iEraScorePerUnitPromotionEarned,
};

inline void CheckErasFixture(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct ErasFixture : Simulation::Initialization::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map;
    Simulation::Initialization::Initializer game{config, processor, gameplay, map, *this};
    GameCore::Game::GreatPeople people;
    GameCore::Game::Techs tech;
    GameCore::Game::Culture civics;
    Score::Eras scores;
    std::unique_ptr<GameCore::Game::Eras> component = std::make_unique<GameCore::Game::Eras>(game, people, tech, civics, scores);
    GameCore::Game::Eras& world = *component;
    GameCore::Player::Eras player{world, 0};
    std::vector<std::tuple<Simulation::Initialization::Step, ErasInt, ErasInt>> steps;
    std::vector<std::tuple<ErasHash, ErasInt, std::optional<ErasInt>>> reports;
    std::vector<ErasInt> agendas;

    ErasFixture() {
        config.start_era = 0x3000;
        config.start_eras = {{0x3000, -4000}};
        config.eras = {{0x4000, 1}, {0x3000, 0}, {0x5000, 2}, {0x6000, 1}};
        config.turn_from_date = [](auto...) { return 4; };
        people.eras = {{1, 0}, {0, 0}, {2, 0}, {1, 0}};
        world.durations = {{40, 60}, {40, 60, -3}, {}, {40, 60}};
        world.effects.report = [&](ErasHash type, ErasInt first, std::optional<ErasInt> second) {
            reports.emplace_back(type, first, second);
        };
        game.lists.majors = {1, 0};
        for (ErasInt id : game.lists.majors) {
            processor.players[id].alive = processor.players[id].major = true;
            game.players[id].era = 1;
        }
        processor.players[0].human = true;
        world.Reset();
    }

    void Run(Simulation::Initialization::Step step, ErasInt id, ErasInt arg) override {
        steps.emplace_back(step, id, arg);
        if (step == Simulation::Initialization::Step::player_era_signal) {
            CheckErasFixture(game.players[id].era == arg && player.GetGameEra() == -1, "activation signal order");
            world.SetCurrentEra(0, 88);
        }
    }
    bool AIActive() const override { return false; }
    ErasHash ComponentCount() const override { return 0; }
    ErasInt EngineLocalPlayer() const override { return -1; }
    ErasInt HistoricalAgenda(ErasInt) const override { return -1; }
    void SelectRandomAgendas(const Simulation::Initialization::RandomAgenda& row, ErasInt id) override {
        CheckErasFixture(id == -1 && world.GetCurrentEra() == GameCore::EraTypes(1) && world.HasGoldenAge(0), "agenda order");
        agendas.push_back(row.era);
        (void)gameplay.Get(8);
    }
    Simulation::Initialization::Script ResolveScriptPath() override { return Simulation::Initialization::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(Simulation::Initialization::Error, ErasHash) override {}
};

} // namespace Simulation::Test
