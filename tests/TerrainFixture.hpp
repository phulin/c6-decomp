#pragma once

#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::terrain;
namespace init = c6::initialization;
namespace py = c6::plot_yield;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    init::Configuration config;
    Processor processor;
    Random gameplay{true}, map_rng;
    Map map{32, 16, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules yields{map, defs};
    builder::World build{cities, yields};
    visibility::Manager sight{game};
    harvest::World harvest{build, sight};
    wonders::World land{build};
    Builder b{harvest, land};
    const Plot& p = *map.GetPlot(0, 6);
    py::Plot& tile = yields.plots.at(p.index);

    Fixture() {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains.resize(17);
        defs.terrains[1].hash = 0x83e7c630;
        defs.terrains[15].water = defs.terrains[16].water = true;
        defs.features = {{5000}, {5001, true}, {5002, true}, {5003}};
        defs.districts = {{py::city_center}};
        b.features.resize(defs.features.size());
        for (auto& def : b.features) def.valid_terrains = {0};
        for (Id index = 0; index < Id(map.GetPlotCount()); ++index) terrain_at(index, 0);
        b.land_plots = map.GetPlotCount();
        config.slots[0] = init::Slot{3, 1, 2, init::major};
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

    void Send(movement::Event) override {}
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
};

} // namespace
