#pragma once

#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <stdexcept>

namespace c6::test {
namespace init = initialization;
namespace py = plot_yield;

struct ConstructionFixture : init::Effects, religion::Effects, religion::FaithEffects, movement::Reporter {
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
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
    init::Configuration config;
    Processor processor;
    Random gameplay, map_rng;
    Map map{16, 12, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{{0,1,2,3,4,5}};
    py::Rules yields{map, defs};
    py::Player viewer;
    builder::World builder{cities, yields};
    wonders::World world{builder};
    found_city::Record& city = cities.players[0].cities.try_emplace(42, WorkerCityID{0, 42},
        grants.State(0).religion).first->second;
    CityBuildQueue& queue = city.queue;
    const Map::Plot* p = map.GetPlot(6, 6);
    py::Plot& plot = yields.plots.at(p->index);
    builder::Tile& tile = builder.tiles.at(p->index);
    ConstructionFixture() {
        cities.plots.resize(map.GetPlotCount());
        city.identity.location = {5, 6};
        city.buildings.entries.resize(1);
        defs.terrains = {{100}, {101, true}, {102, true}};
        defs.features = {{200}, {201, true}, {202}};
        defs.districts = {{py::city_center}, {301}, {302}, {0x62f1b509}};
        defs.resources = {{400, 500, "bonus"}, {401, 501, "strategic"}};
        viewer.unlocked = std::vector<bool>(2);
        yields.players.slots[0] = {0, &viewer};
        yields.cities.push_back({city.key, map.GetPlotIndex(city.identity.location), &city.buildings});
        plot.owner = 0;
        plot.city_id = 42;
        plot.terrain = 0;
    }
    const Map::Plot* neighbor(int d) const { return map.GetAdjacentPlot(p->location, d); }
    py::Plot& other(int d) { return yields.plots.at(neighbor(d)->index); }
};

} // namespace c6::test
