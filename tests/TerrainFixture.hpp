#pragma once
#include "GameCore/Game/Religion.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"

#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Terrain;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map{32, 16, true, false};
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
    GameCore::Map::Instance mapInstance{map, land};
    GameCore::Map::Player::Visibility::Manager& sight = mapInstance.EditPlayerVisibility();
    GameCore::Map::Terrain::Builder& b = mapInstance.GetTerrainBuilder();
    Harvest::World& harvest = b.world;
    const Plot& p = *map.GetPlot(0, 6);
    py::Plot& tile = yields.plots.at(p.index);

    Fixture() {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains.resize(17);
        defs.terrains[1].hash = 0x83e7c630;
        defs.terrains[15].water = defs.terrains[16].water = true;
        defs.features = PlotRows::features({{5000}, {5001, true}, {5002, true}, {5003}});
        defs.districts = {{py::city_center}};
        b.features.resize(defs.features.size());
        for (auto& def : b.features) def.valid_terrains = {0};
        for (Id index = 0; index < Id(map.GetPlotCount()); ++index) terrain_at(index, 0);
        b.land_plots = map.GetPlotCount();
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        game.allocation = {0};
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(32, 16, true, false);
    }

    Id neighbor(Id d) const { return map.GetAdjacentPlot(p.location, d)->index; }
    void terrain_at(Id index, Id type) {
        auto& plot = yields.plots.at(index);
        plot.terrain = type;
        cities.plots.at(index).terrain = type;
        cities.plots.at(index).water = plot.IsWater(defs);
    }

    void Send(Simulation::Movement::Event) override {}
    void Run(init::Step, Id, Id) override {}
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
};

} // namespace
