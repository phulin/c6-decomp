#pragma once

#include "GameCore/Fractal/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Script.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Player/Discovery.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
using namespace c6;
using namespace c6::map;
namespace init = c6::initialization;
namespace py = c6::plot_yield;

template<class Faith>
struct MapFixture : init::Effects, Faith, religion::Effects, combat::HealthEffects,
                    movement::Reporter {
    void Kill(combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}
    void Send(movement::Event) override {}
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
    Random gameplay{true}, map_rng;
    Map map;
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
    wonders::World land{build};
    visibility::Manager sight{game};
    harvest::World harvest{build, sight};
    terrain::Builder terrain{harvest, land};
    Instance world{map, terrain};

    MapFixture(Id width = 5, Id height = 4, bool wrap = false) : map(width, height, wrap, false) {
        game.map_instance = &world;
        game.visibility = &sight;
        cities.plots.resize(map.GetPlotCount());
        cities.BindPlotYields(yields);
        defs.terrains.resize(4);
        defs.terrains[0].classes = {17, 13};
        defs.terrains[1].hills = true;
        defs.terrains[3].water = true;
        defs.features = {{71, true}, {72}};
        defs.resources.resize(2);
        defs.resources[1].hash = 0xabcd;
        defs.yields = {{11}, {12}};
        build.definitions.resize(3);
    }
};

using Fixture = MapFixture<religion::FaithEffects>;

} // namespace
