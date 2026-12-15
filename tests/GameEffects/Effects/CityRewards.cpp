#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/Effects/GrantYieldPerExcessLuxuries.hpp"
#include "GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"
#include "GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"
#include "GameEffects/Effects/PurchaseProductionInCity.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "CityProductionFixture.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Modifiers;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Definition::Resource luxury[1]{{.class_name = "RESOURCECLASS_LUXURY", .happiness = 1}};
    GameCore::Player::Resources resources{luxury};
    GameCore::Player::Influence influence;
    Initialization::GrantPlayer& owner = grants.State(0);
    PlayerUpkeep upkeep{techs, owner.techs, owner.treasury, culture, owner.culture, influence, resources};
    const std::string yield_names[6]{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD",
                                     "YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"};
    const std::string feature_names[2]{"FEATURE_FOREST", "FEATURE_MARSH"};
    CityRewardBindings bindings{builder, yield_names, feature_names};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> def = std::make_shared<GameEffects::SimpleModifierDefinition>();

    Fixture() {
        game.players[0].id = 0;
        game.players[0].initialized = true;
        config.slots[0].civilization = 7;
        processor.players[0].valid = true;
        game.players[0].upkeep = &upkeep;
        grants.economic = Economic{150};
        resources.Stock()[0].amounts[0] = 4;
    }
};

void festival_yield() {
    Fixture f;
    GameEffects::Effects::GrantYieldPerExcessLuxuries grant(f.bindings);
    f.def->arguments = {{"YieldType", "YIELD_CULTURE"}, {"Amount", "50"}};
    check(grant.Initialize(f.def) && grant.yield == 4 && grant.amount == 50, "festival arguments");
    check(grant.Apply(f.city) && f.owner.culture.overflow_q8 == 225 * 256, "speed after luxury count");
    check(!grant.SupportsRemove() && !grant.Remove(f.city) && f.owner.culture.overflow_q8 == 225 * 256,
          "festival grant persists");
    f.def->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "1.99"}};
    check(grant.Initialize(f.def) && grant.amount == 1 && grant.Apply(f.city) &&
          f.owner.treasury.GetGoldBalance() == 4 * 256, "truncate before count, speed then truncate again");
    f.def->arguments = {{"YieldType", "unknown"}};
    check(grant.Initialize(f.def) && grant.yield == -1 && !grant.amount && !f.gameplay.GetCallCount(),
          "unresolved yield and missing amount");
}

void festival_tourism() {
    Fixture f;
    GameEffects::Effects::GrantTourismPerExcessLuxuries grant(f.bindings);
    GameCore::Player::Culture first(f.culture), last(f.culture);
    Simulation::Civics::Major majors[]{{3, 0, first}, {0, 0, f.owner.culture}, {1, 1, last}};
    Simulation::Civics::TourismWorld world{majors[1], majors, 3};
    f.bindings.tourism = [&](int owner) -> const Simulation::Civics::TourismWorld& {
        check(owner == 0, "tourism owner");
        return world;
    };
    f.culture.tourism_to_move_citizen = 75;
    f.culture.culture_per_citizen = 100;
    first.staycationers = last.staycationers = 2;
    f.def->arguments = {{"Amount", "50.75"}};
    check(grant.Initialize(f.def) && grant.amount == 50 && grant.Apply(f.city), "tourism reward");
    auto& culture = f.owner.culture;
    check(culture.GetTourismOn(3) == 225 * 256 && culture.GetTourismOn(1) == 225 * 256 &&
          !culture.GetTourismOn(0) && !culture.GetTourismOn(2), "include unmet teammate, skip owner");
    check(culture.GetTouristsFrom(3) == 1 && first.staycationers == 1 &&
          culture.GetTouristsFrom(1) == 1 && last.staycationers == 1, "immediate recomputation");
    check(!grant.SupportsRemove() && !grant.Remove(f.city) && culture.GetTourismOn(3) == 225 * 256,
          "tourism persists");
    f.def->arguments.clear();
    culture.tourists_from[1] = 0;
    check(grant.Initialize(f.def) && grant.amount == 0 && grant.Apply(f.city) &&
          culture.GetTouristsFrom(1) == 1 && !f.gameplay.GetCallCount(), "zero amount still recomputes");
}

void feature_yield() {
    Fixture f;
    GameEffects::Effects::GrantYieldPerFeatureTypeInCity grant(f.bindings);
    f.def->arguments = {{"FeatureType", "FEATURE_MARSH"}, {"YieldType", "YIELD_SCIENCE"}, {"Amount", "100"}};
    check(grant.Initialize(f.def) && grant.feature == 1 && grant.yield == 3 && grant.amount == 100,
          "Biosphere arguments");
    f.city.identity.location = {0, 0};
    f.yields.cities.push_back({{1, 42}});
    f.yields.cities.push_back({{0, 43}});
    int present = 0;
    for (int i = 0; i < int(FoundCity::CityHexspace::GetNumPlots()); ++i) {
        const auto* p = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.city, i);
        if (!p) continue;
        auto& plot = f.cities.plots.at(p->index);
        f.yields.plots.at(p->index).feature = present == 3 ? 0 : 1;
        if (present < 4) {
            plot.owner = present == 1 ? 1 : 0;
            plot.working = WorkerCityID{plot.owner, present == 2 ? 43u : 42u};
        }
        ++present;
    }
    check(present >= 5 && present < int(FoundCity::CityHexspace::GetNumPlots()), "edge hexspace");
    int reports = 0;
    f.owner.research_effects.report = [&](auto, int) { ++reports; };
    check(grant.Apply(f.city) && f.owner.techs.overflow_q8 == 200 * 256 && reports == 1,
          "match working city ID only, include center, no speed adjustment");
    check(!grant.SupportsRemove() && !grant.Remove(f.city) && reports == 1, "feature yield persists");
    for (auto& plot : f.cities.plots) plot.working.reset();
    check(grant.Apply(f.city) && reports == 2 && f.owner.techs.overflow_q8 == 200 * 256,
          "zero matches still grant zero");
    f.def->arguments.clear();
    check(grant.Initialize(f.def) && grant.feature == -1 && grant.yield == -1 && !grant.amount &&
          !f.gameplay.GetCallCount(), "feature defaults");
}

void purchase_production() {
    Fixture f;
    Test::DefinitionContext context{f.game};
    f.game.players[0].game = &f.game;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto subject = std::make_shared<GameEffects::Objects::City>(objects, &f.city, 0, 0);
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity> factory;
    auto purchase = factory.Create({effects, std::make_shared<DefinitionRef>(f.def), owner});
    check(purchase && !purchase->Apply(owner, 0), "no arguments required and subject must be a city");
    BuildingWork work;
    BuildingCompletion completion{.buildings = f.city.buildings, .game_era = 3, .work = &work};
    BuildingDefinition row;
    row.rules = {.cost = 10, .type_hash = 123, .wonder = true};
    row.completion = &completion;
    row.requires_placement = true;
    BuildingProduction production{std::span{&row, 1}};
    Wonders::Construction site{f.world, f.city};
    site.free_tiles = 0;
    production.wonders = &site;
    f.world.definitions[0] = {};
    f.plot.wonder = 0;
    f.queue.effects.buildings = &production;
    f.queue.valid_wonder_features = std::vector<bool>(3);
    f.queue.wonder_feature_multipliers_q8.resize(3, 256);
    auto& queue = f.queue;
    auto& gold = f.owner.treasury;
    queue.entries = {{{ProductionKind::building, 0}}};
    queue.construction_plots = {static_cast<short>(f.p->index)};
    queue.buildings_q8 = {2 * 256 + 128};
    gold.SetGoldBalance(9 * 256 + 100);
    f.game.players[0].initialized = false;
    check(!purchase->Apply(subject, 0) && queue.buildings_q8[0] == 640 &&
          gold.GetGoldBalance() == 2404, "query front before rejecting invalid owner");
    f.game.players[0].initialized = true;
    int progress_at_payment = -1;
    gold.gold_report = [&](int) { progress_at_payment = queue.GetCurrentBuildProgress(); };
    check(purchase->Apply(subject, 0) && progress_at_payment == 6 * 256 + 128 &&
          gold.GetGoldBalance() == 356, "partial progress before payment, odd fractional gold");
    gold.SetGoldBalance(30 * 256);
    check(purchase->Apply(subject, 0) && progress_at_payment == 0 && queue.entries.empty() &&
          f.city.buildings.GetBuildingLocation(0) == f.p->index && !queue.overflow_q8 &&
          gold.GetGoldBalance() == 22 * 256, "whole remaining cost and zero base");
    check(purchase->Apply(subject, 0) && gold.GetGoldBalance() == 22 * 256, "empty queue still succeeds");
    queue.entries = {{{ProductionKind::unit, 0}}};
    TrainingDefinition unit;
    PlayerUnitProduction costs;
    costs.entries.resize(1);
    costs.entries[0].cost = 10;
    UnitTraining training{std::span{&unit, 1}, costs, &f.city.city};
    queue.effects.units = &training;
    queue.unit_modifiers.resize(1);
    queue.units_q8 = {5 * 256};
    queue.overflow_q8 = 3;
    gold.SetGoldBalance(0);
    check(purchase->Apply(subject, 0) && queue.units_q8[0] == 5 * 256 + 3 && !queue.overflow_q8,
          "zero gold still runs AddProgress on a non-wonder");
    queue.units_q8[0] = 5 * 256;
    gold.SetGoldBalance(-5 * 256);
    check(purchase->Apply(subject, 0) && queue.units_q8[0] == 3 * 256 && gold.GetGoldBalance() == -256,
          "signed division toward zero without a lower bound");
    check(!purchase->SupportsRemove() && !purchase->Remove(subject, 0) && gold.GetGoldBalance() == -256 &&
          queue.units_q8[0] == 3 * 256 && !f.gameplay.GetCallCount(), "purchase cannot be undone");
}
} // namespace

int main() {
    festival_yield();
    festival_tourism();
    feature_yield();
    purchase_production();
}
