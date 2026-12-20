#pragma once
#include "Simulation/Religion/City.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include <stdexcept>

namespace Simulation::Test {
namespace init = Initialization;
namespace py = PlotYield;

struct ConstructionFixture : init::Effects, Simulation::Religion::Effects, Simulation::Religion::FaithEffects, Simulation::Movement::Reporter {
    using Id = init::Id;
    using Hash = init::Hash;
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
    void Send(Simulation::Movement::Event) override {}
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
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{16, 12, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0,1,2,3,4,5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    py::Player viewer;
    GameCore::Map::Improvement::Builder builder{cities, yields};
    Wonders::World world{builder};
    GameCore::City::Instance& city;
    GameCore::City::BuildQueue& queue = city.queue;
    const GameCore::Map::IInstance::Plot* p = map.GetPlot(6, 6);
    py::Plot& plot = yields.plots.at(p->index);
    Builder::Tile& tile = builder.tiles.at(p->index);
    ConstructionFixture(Hash cityID = 42)
        : city(cities.players[0].cities.try_emplace(cityID, WorkerCityID{0, cityID},
                                                   grants.State(0).religion).first->second) {
        cities.plots.resize(map.GetPlotCount());
        city.identity.location = {5, 6};
        city.buildings.entries.resize(1);
        defs.terrains = PlotRows::terrains({{100}, {101, true}, {102, true}});
        defs.features = PlotRows::features({{200}, {201, true}, {202}});
        defs.districts = {{py::city_center}, {301}, {302}, {0x62f1b509}};
        defs.resources = PlotRows::resources({{400, 500, "bonus"}, {401, 501, "strategic"}});
        viewer.unlocked = std::vector<bool>(2);
        yields.players.slots[0] = {0, &viewer};
        yields.cities.push_back({city.key, map.GetPlotIndex(city.identity.location), &city.buildings});
        plot.owner = 0;
        plot.city_id = cityID;
        plot.terrain = 0;
    }
    const GameCore::Map::IInstance::Plot* neighbor(int d) const { return map.GetAdjacentPlot(p->location, d); }
    py::Plot& other(int d) { return yields.plots.at(neighbor(d)->index); }
};

} // namespace Simulation::Test
