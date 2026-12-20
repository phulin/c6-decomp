#pragma once

#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Congress/Manager.hpp"

#include "GameCore/Unit/Owner.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"

#include <array>
#include <stdexcept>
#include <string>

namespace owner_tests {
using namespace Simulation;
using namespace Simulation::UnitOwner;
namespace init = Initialization;
namespace ops = SkipTurn;
namespace rel = Simulation::Religion;

inline void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

inline constexpr PlotCoord center{0, 4};
inline constexpr Id apostle = 0, warrior = 1, barbarians = 2;

struct Fixture : init::Effects, rel::FoundingEffects, rel::Effects, Simulation::Movement::Reporter,
                 Combat::HealthEffects, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{12, 9, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Unit::Manager lifetime{cities};
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 2> stats_defs{};
    GameCore::Player::Stats stats{initialize().treasury, congress, {}, {}, stats_defs};
    CityTraining live{grants, stats, 0, init::none, center};
    std::array<PromotionUnitType, 2> classes{};
    std::array<PromotionType, 4> promotions{};
    PlayerPromotions pool{gameplay, 5, classes, promotions};
    struct Flags { bool ready = false, notify = false; };
    std::map<Unit*, Flags> flags;
    std::map<Unit*, GameCore::Unit::Experience> experience;
    Manager transfer{lifetime, live, *this, *this, [this](Unit& u) -> GameCore::Unit::Experience& { return xp(u); }};
    std::vector<ops::Event> events;
    std::string trace;

    GameCore::Unit::Experience& xp(Unit& unit) {
        auto& state = flags[&unit];
        return experience.try_emplace(&unit, unit, unit.health, pool, state.ready, state.notify).first->second;
    }

    Simulation::Movement::Unit& moving(Unit& unit) {
        return grants.players.at(unit.owner).movement.units.at(unit.id);
    }

    init::GrantPlayer& initialize() {
        game.grants = &grants;
        for (Id i : {0, 1, barbarians}) {
            config.slots[i] = GameCore::Configuration::Player::Instance{3, 1, 2, i == barbarians ? init::barbarian : init::major};
            processor.players[i].valid = true;
        }
        grants.types.resize(2);
        return grants.State(0);
    }

    Fixture() {
        grants.types[apostle].hash = 0x10001;
        grants.types[apostle].spread_charges = 3;
        grants.types[apostle].base_moves = 4;
        grants.types[warrior].hash = 0x10002;
        grants.types[warrior].base_moves = 2;
        grants.types[warrior].combat = 20;
        grants.types[warrior].build_charges = 3;
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed = true}; };
        cities.plots.resize(map.GetPlotCount());
        cities.plots.at(map.GetPlotIndex(center)).owner = 0;
        cities.dispatch = [this](FoundCity::Step step, auto*, auto*, Id) {
            if (step == FoundCity::Step::delayed_death) trace += "death ";
            if (step == FoundCity::Step::remove_sight) trace += "sight ";
        };
        gameplay.Initialize(123);
        map_rng.Initialize(321);
    }

    void unchanged_rng() const {
        check(gameplay.GetSeed() == 123 && gameplay.GetCallCount() == 0 &&
              map_rng.GetSeed() == 321 && map_rng.GetCallCount() == 0, "unexpected RNG draw");
    }

    void Send(Simulation::Movement::Event) override {}
    void Kill(Combat::MeleeUnit& u, bool delay, Id player) override { lifetime.Kill(u, delay, player); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override { trace += "damage "; }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event event) override {
        events.push_back(event);
        trace += "event ";
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, rel::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, rel::FaithItem, Id) override {}
    void Notify(Id, rel::FaithNotice type) override {
        if (type == rel::FaithNotice::choose_belief) trace += "choose ";
    }
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, rel::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override { return 0; }
    void BeliefAdded(Id, Id, Id) override {}
    void CityPantheonChanged(GameCore::City::Religion&, Id, Id) override {}
    void ReportPantheon(Id, Id) override {}
    void PantheonFounded(Id, Id) override {}
    void ReportHolyCity(const GameCore::City::Religion&) override {}
    void ReportFounding(Id, Id) override {}
    void ReligionFounded(Id, Id) override {}
    void ReportBelief(Id, Id) override {}
    void FoundedReligionAIEvent(Id) override {}
    void BeliefEarned(Id) override { trace += "earned "; }
    void ReportBeliefsEarned(Id) override { trace += "count "; }
    void ReportOperation(Id, Hash) override {}
    void FounderActivated(Unit&, Id) override {}
    void FounderChosen(Id) override {}
};
} // namespace owner_tests
