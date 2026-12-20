#pragma once
#include "GameCore/Player/Processor.hpp"
#include "Simulation/Movement/Reporter.hpp"
#include "Simulation/Religion/City.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"

#include "GameCore/Fractal/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Script.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Player/Discovery.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;
using namespace Simulation::Map;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;

template<class Faith>
struct MapFixture : init::Effects, Faith, Simulation::Religion::Effects, Combat::HealthEffects,
                    Simulation::Movement::Reporter {
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    void Send(Simulation::Movement::Event) override {}
    void Run(init::Step step, Id, Id) override {
        if (step == init::Step::map_init_data)
            game.parameters.emplace(6, 3, 120, -150, false, false, 97);
        if (step == init::Step::initialize_map || step == init::Step::initialize_map_manager)
            throw std::runtime_error("unexpected fallback");
    }
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map;
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    GameCore::Map::Improvement::Builder build{cities, yields};
    Wonders::World land{build};
    GameCore::Map::Instance world{map, land};
    GameCore::Map::Player::Visibility::Manager& sight = world.EditPlayerVisibility();
    GameCore::Map::Terrain::Builder& terrain = world.GetTerrainBuilder();
    Harvest::World& harvest = terrain.world;

    MapFixture(Id width = 5, Id height = 4, bool wrap = false) : map(width, height, wrap, false) {
        game.map_instance = &world;
        game.visibility = &sight;
        cities.plots.resize(map.GetPlotCount());
        cities.BindPlotYields(yields);
        defs.terrains.resize(4);
        defs.terrains[0].classes = {17, 13};
        defs.terrains[1].hills = true;
        defs.terrains[3].water = true;
        defs.features = PlotRows::features({{71, true}, {72}});
        defs.resources.resize(2);
        defs.resources[1].hash = 0xabcd;
        defs.yields = {{11}, {12}};
        build.definitions.resize(3);
    }
};

using Fixture = MapFixture<Simulation::Religion::FaithEffects>;

} // namespace
