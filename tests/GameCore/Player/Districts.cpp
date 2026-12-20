#include "Simulation/Stats/Units.hpp"
#include "PlayerArchiveFixture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "ResearchFixture.hpp"
#include "ConstructionFixture.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void record_defaults() {
    using namespace GameCore;
    static_assert(sizeof(GameCore::Player::DistrictCreateYield) == 20);
    static_assert(sizeof(GameCore::Player::DistrictCreateUnit) == 8);
    static_assert(sizeof(GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass) == 12);
    static_assert(sizeof(GameCore::Player::DistrictUnlockTech) == 8);
    static_assert(sizeof(GameCore::Player::DistrictUnlockCivic) == 8);

    const GameCore::Player::DistrictCreateYield yield;
    check(yield.m_eDistrict == DistrictTypes{-1} && yield.m_eYield == YieldTypes{-1} && !yield.m_iAmount &&
          !yield.m_bYieldBasedOnAppeal && !yield.m_bMustReplaceImprovement &&
          yield.m_eImprovement == ImprovementTypes{-1}, "creation yield has no target, flags or award");
    const GameCore::Player::DistrictCreateUnit unit;
    check(unit.m_eDistrict == DistrictTypes{-1} && unit.m_eUnitTypeHash == 0xf980f0fdu,
          "creation unit starts with the NO_UNIT hash");
    const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass grant;
    check(grant.m_eAbility == UnitAbilityTypes{-1} && grant.m_eDistrict == DistrictTypes{-1} &&
          grant.m_ePromotionClass == UnitPromotionClassTypes::NO_PROMOTION_CLASS,
          "ability grant has no district, ability or promotion class");
    const GameCore::Player::DistrictUnlockTech tech;
    const GameCore::Player::DistrictUnlockCivic civic;
    check(tech.m_eDistrict == DistrictTypes{-1} && tech.m_eTechnology == TechTypes{-1} &&
          civic.m_eDistrict == DistrictTypes{-1} && civic.m_eCivic == CivicTypes{-1},
          "both unlock types start with invalid keys and requirements");
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Instance& owner = game.players[0];
    init::GrantPlayer& roster = grants.State(0);
    GameCore::Game::Signals& signals = game.GetSignals();
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(2)};
    PlayerUpkeep active{techs, roster.techs, roster.treasury, culture, roster.culture, influence, stock};
    std::array<ZoningDefinition, 3> types{};
    init::DistrictManager player;
    GameCore::City::Districts districts{player, yields, {}, yields.cities.front().center};
    DistrictConstruction::World sites{world, types};
    DistrictConstruction::Construction build{sites, city};
    const std::array<Id, 3> order{2, 0, 1};
    BuildingWork work{};
    std::array<BuildingDefinition, 3> rows{};
    std::vector<BuildingCompletion> completions;
    PlayerBuildingProduction building_player;
    BuildingProduction buildings{rows};
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 2> unit_stats{};
    GameCore::Player::Stats stats{roster.treasury, congress, {}, {}, unit_stats};
    std::array<TrainingDefinition, 2> units{};
    PlayerUnitProduction costs;
    UnitTraining training{units, costs, &city.city};
    CityTraining live{grants, stats, 0, 42, city.GetLocation()};

    Fixture() {
        game.InitializePlayerManager();
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        game.ManagerInitializePlayer(0, -1);
        owner.upkeep = &active;
        owner.InitializeListeners(*this);
        game.InitializeLists();
        game.grants = &grants;
        types[1].building_references = order;
        signals.build = &builder;
        signals.districts = types;
        signals.buildings = rows;
        builder.players[0].stock = &stock;
        player.definitions = types;
        const init::DistrictTraits::Row traits[3]{};
        player.Initialize(owner, {std::span<const Id>{}, {}, traits}, 0);
        build.Bind(districts);
        city.plot_state.center = districts.center;
        queue.zoning_plots.assign(3, -1);
        queue.districts_q8.assign(3, 0);
        queue.district_multipliers_q8.assign(3, 256);

        city.buildings.entries.resize(3);
        queue.construction_plots.assign(3, -1);
        queue.buildings_q8.resize(3);
        queue.effects.buildings = &buildings;
        buildings.city = &city;
        buildings.game = &cities;
        buildings.player = &building_player;
        building_player.build_buildings = {0, 1, 2};
        completions.reserve(3);
        for (Id base : {10, 20, 30}) {
            auto& row = rows[completions.size()];
            completions.push_back({.buildings = city.buildings, .game_era = 3, .definition_cost = base, .work = &work});
            row.rules.cost = 100 - base;
            row.rules.prerequisite_district = 1;
            row.completion = &completions.back();
        }

        roster.build_units = {0, 1};
        grants.types = {{.hash = 0x80002001}, {.hash = 0x80002002}};
        grants.abilities = {{.all_units = true, .inactive = true}, {.inactive = true}};
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed = true}; };
        unit_stats[0].promotion_class = unit_stats[1].promotion_class = 4;
        stats.player = &roster;
        active.stats = &stats;
        costs.entries.resize(2);
        training.creation = &live;
        queue.effects.units = &training;
        gameplay.Initialize(73);
    }
    DistrictWork& make(Id type = 1) {
        auto* district = build.Create(p->location, type, false, false);
        check(district, "placed district");
        return *district;
    }
    void unchanged() const {
        check(gameplay.GetSeed() == 73 && !gameplay.GetCallCount(), "unexpected gameplay draw");
    }
};

void counters() {
    Fixture f;
    auto& p = f.player;
    check(&p.EditPlayer() == &f.owner && !p.GetFreeBuildingWhenSpecialtyDistrictConstructed() &&
          !p.GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(-1) &&
          !p.GetSpecificDistrictGrantEnvoys(-1), "initialized manager and no district sentinel");
    p.RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    check(p.free_buildings == -1 && !p.GetFreeBuildingWhenSpecialtyDistrictConstructed(), "signed free count");
    p.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    p.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    p.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(1, 2);
    p.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(1, -1);
    check(p.GetFreeBuildingWhenSpecialtyDistrictConstructed() &&
          p.GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(1) &&
          !p.GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(2), "independent exception stacks");
    p.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(1, -2);
    check(!p.GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(1), "negative exception");
    p.ChangeEnvoysNonSpecialty(INT32_MAX);
    p.ChangeEnvoysNonSpecialty(1);
    p.ChangeSpecificDistrictGrantEnvoys(1, INT32_MIN);
    p.ChangeSpecificDistrictGrantEnvoys(1, -1);
    check(p.GetEnvoysNonSpecialty() == INT32_MIN && p.GetSpecificDistrictGrantEnvoys(1) == INT32_MAX &&
          !p.GetSpecificDistrictGrantEnvoys(0), "envoy counters wrap independently");
    f.unchanged();
}

void grant_modifiers() {
    using namespace GameCore::Definition;
    Fixture f;
    auto& p = f.player;
    Simulation::Test::GrantAmountFixture live{f};
    auto general = Simulation::Test::CreateAmount<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>(live, "-0.00390625");
    Test::DefinitionContext catalog{f.game};
    catalog.context.m_pkDefinitions = std::make_unique<Repository>();
    auto district = std::make_unique<District>();
    district->SetDistrictType("ZONE");
    district->SetCollectionIndex(1);
    const_cast<DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions()).push_back(std::move(district));
    auto promotion = std::make_unique<UnitPromotionClass>();
    promotion->SetPromotionClassType("MELEE");
    promotion->SetCollectionIndex(4);
    const_cast<UnitPromotionClassCollection&>(GameCore::Definitions::GetUnitPromotionClassDefinitions()).push_back(std::move(promotion));
    auto ability = std::make_unique<UnitAbility>();
    ability->SetUnitAbilityType("BONUS");
    ability->SetCollectionIndex(0);
    const_cast<UnitAbilityCollection&>(GameCore::Definitions::GetUnitAbilityDefinitions()).push_back(std::move(ability));
    using namespace GameEffects::Effects;
    using GameEffects::Factories::EffectFactory;
    check(general->Apply(live.recipient, 0) && p.GetEnvoysNonSpecialty() == -1 &&
          general->Remove(live.recipient, 0) && !p.GetEnvoysNonSpecialty(), "signed Q8 envoy effect");
    live.definition->arguments = {{"Amount", "2.99609375"}, {"DistrictType", "ZONE"}};
    auto specific = EffectFactory<PlayerAdjustSpecificDistrictGrantEnvoys>().Create(live.params);
    check(specific && specific->Apply(live.recipient, 0) && p.GetSpecificDistrictGrantEnvoys(1) == 2 &&
          specific->Remove(live.recipient, 0) && !p.GetSpecificDistrictGrantEnvoys(1), "specific district amount and removal");
    auto free = Test::CreateAmount<PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>(live, "-0.00390625");
    check(free->Apply(live.recipient, 0) && free->Apply(live.recipient, 0) && free->Remove(live.recipient, 0) &&
          p.GetFreeBuildingWhenSpecialtyDistrictConstructed(), "free building ignores amount");
    live.definition->arguments = {{"DistrictType", "ZONE"}};
    auto except = EffectFactory<PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>().Create(live.params);
    check(except && except->Apply(live.recipient, 0) && p.GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(1) &&
          except->Remove(live.recipient, 0) && !p.GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(1), "exception effect");
    EffectFactory<PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> factory;
    check(!factory.Create(live.params), "missing promotion class");
    live.definition->arguments = {{"UnitPromotionClass", "MELEE"}};
    check(!factory.Create(live.params), "missing district");
    live.definition->arguments = {{"UnitPromotionClass", "MELEE"}, {"DistrictType", "ZONE"}};
    auto units = factory.Create(live.params);
    check(units && units->Apply(live.recipient, 0) && int(p.AbilityGrants().front().m_eAbility) == -1 &&
          units->Remove(live.recipient, 0), "ability is optional");
    live.definition->arguments = {{"UnitPromotionClass", "MELEE"}, {"DistrictType", "ZONE"}, {"UnitAbilityType", "BONUS"}};
    units = factory.Create(live.params);
    check(units && units->Apply(live.recipient, 0) && p.AbilityGrants().size() == 1 &&
          int(p.AbilityGrants()[0].m_eAbility) == 0 && int(p.AbilityGrants()[0].m_eDistrict) == 1 &&
          int(p.AbilityGrants()[0].m_ePromotionClass) == 4 && units->Remove(live.recipient, 0) &&
          units->Remove(live.recipient, 0) && p.AbilityGrants().empty(), "ability granted by district and class");
    f.unchanged();
}

void rejected() {
    Fixture f;
    auto& p = f.player;
    auto& d = f.make();
    p.ChangeEnvoysNonSpecialty(1);
    p.ChangeSpecificDistrictGrantEnvoys(1, 2);
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    p.OnDistrictConstructed(nullptr, true);
    d.SetLocation(f.map, 0, -2);
    p.OnDistrictConstructed(&d, true);
    d.SetLocation(f.map, 6, 6);
    d.SetType(-1);
    p.OnDistrictConstructed(&d, true);
    d.SetType(1);
    f.types[1].present = false;
    p.OnDistrictConstructed(&d, true);
    f.types[1].present = true;
    f.plot.owner = 1;
    p.OnDistrictConstructed(&d, true);
    f.plot.owner = 0;
    f.types[1].internal = true;
    p.OnDistrictConstructed(&d, true);
    f.types[1].internal = false;
    d.SetComplete(true, false, &f.sites);
    check(d.IsComplete() && !f.influence.GetTokensToGive() && f.roster.units.empty(),
          "transfer replay, missing, foreign and internal districts skip construction grants");
    f.unchanged();
}

void envoys() {
    Fixture f;
    auto& p = f.player;
    auto& d = f.make();
    p.ChangeEnvoysNonSpecialty(2);
    p.ChangeSpecificDistrictGrantEnvoys(1, 3);
    f.tile.resource_count = 3;
    f.plot.resource = 0;
    std::vector<int> balances;
    f.active.observe_influence = [&](const auto& owner, Influence::Signal event) {
        if (event != Influence::Signal::InfluenceChanged) return;
        check(f.stock.GetResourceAmount(0, ResourceOwnership::Owned) == 3, "resource update precedes envoys");
        balances.push_back(owner.GetTokensToGive());
        if (balances.size() == 1) p.ChangeSpecificDistrictGrantEnvoys(1, 1);
    };
    PlotYield::DistrictState other{2, false, true};
    DistrictWork replacement{other, 0};
    p.replacements.at(1) = GameCore::DistrictTypes(2);
    check(p.Add(replacement), "register replacement");
    d.SetComplete(true, true, &f.sites);
    check(balances == std::vector{2, 6}, "incomplete replacement ignored and specific grant read after callback");
    other.complete = true;
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    p.OnDistrictConstructed(&d, true);
    check(balances.size() == 2 && f.roster.units.size() == 1, "pillaged complete replacement still counts after unit");
    other.complete = false;
    f.city.identity.location = f.p->location;
    p.OnDistrictConstructed(&d, true);
    check(balances == std::vector{2, 6, 10}, "city center receives only the specific award");
    p.ChangeSpecificDistrictGrantEnvoys(1, -5);
    p.ChangeEnvoysNonSpecialty(-3);
    f.city.identity.location = {5, 6};
    p.OnDistrictConstructed(&d, true);
    check(balances.size() == 3, "negative awards ignored");
    f.unchanged();
}

void ability_grants() {
    Fixture f;
    auto& p = f.player;
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(2), GameCore::UnitPromotionClassTypes(4));
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(1), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(9));
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(1), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(9));
    check(p.AbilityGrants().size() == 4 && int(p.AbilityGrants().front().m_eDistrict) == 2,
          "appended by district without deduplication");
    const auto grant = [&](int type) {
        p.CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::DistrictTypes(type), &f.city);
    };
    grant(-1);
    grant(0);
    grant(2);
    p.CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::DistrictTypes(1), nullptr);
    f.make();
    grant(1);
    check(f.roster.units.empty(), "missing district or first matching class unavailable");
    p.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(1), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    p.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(1), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(9));
    check(p.AbilityGrants().size() == 3 && int(p.AbilityGrants()[1].m_eAbility) == 0 &&
          int(p.AbilityGrants()[2].m_ePromotionClass) == 9, "only first exact triple removed");
    f.units[1].tracks_religion = true;
    grant(1);
    check(f.roster.units.empty(), "failed creation has no ability effect");
    f.units[1].tracks_religion = false;
    grant(1);
    check(f.roster.units.size() == 1, "grant allocates one unit");
    const auto& unit = f.roster.units.begin()->second;
    check(unit.GetType() == 1 && unit.GetLocation() == f.p->location &&
          unit.veteran.HasAbility(0) && !unit.veteran.HasAbility(1), "class grant uses exact site and live ability");
    p.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    p.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(1), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(9));
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(-1), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    grant(1);
    check(f.roster.units.size() == 2 && !f.roster.units.rbegin()->second.veteran.HasAbility(0),
          "no ability sentinel keeps the unit");
    f.unchanged();
}

void buildings() {
    Fixture f;
    auto& p = f.player;
    f.make(2);
    p.replacements.at(1) = GameCore::DistrictTypes(2);
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(2), GameCore::UnitPromotionClassTypes(4));
    p.OnBuildingConstructed(nullptr, 1, -1, true);
    f.city.key.owner = 1;
    p.OnBuildingConstructed(&f.city, 1, -1, true);
    f.city.key.owner = 0;
    p.OnBuildingConstructed(&f.city, -1, -1, true);
    f.rows[1].rules.prerequisite_district = -1;
    p.OnBuildingConstructed(&f.city, 1, -1, true);
    f.rows[1].rules.prerequisite_district = 1;
    p.OnBuildingConstructed(&f.city, 1, -1, false);
    check(f.roster.units.empty(), "building guards and transfer flag");
    p.OnBuildingConstructed(&f.city, 1, -1, true);
    check(f.roster.units.size() == 1 && f.roster.units.begin()->second.veteran.HasAbility(0),
          "building maps prerequisite to player replacement and ignores event plot");
    f.queue.effects.buildings = nullptr;
    f.rows[0].rules.type_hash = f.rows[1].rules.type_hash = 0xff112233;
    f.rows[0].rules.prerequisite_district = -1;
    p.OnBuildingConstructed(&f.city, static_cast<int>(0xff112233), -1, true);
    check(f.roster.units.size() == 2, "game definition hash resolves the last duplicate");
    f.unchanged();
}

void specialty() {
    Fixture f;
    auto& p = f.player;
    auto& d = f.make();
    d.state.complete = true;
    f.types[1].requires_population = true;
    p.ChangeEnvoysNonSpecialty(1);
    p.OnDistrictConstructed(&d, true);
    p.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    p.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(1, 1);
    p.OnDistrictConstructed(&d, true);
    p.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(1, -1);
    f.building_player.build_buildings = {-1, 1, -1};
    p.OnDistrictConstructed(&d, true);
    check(!f.city.buildings.HasBuilding(1) && !f.influence.GetTokensToGive(),
          "cheaper unavailable row blocks a later eligible row and specialty skips general envoys");
    f.building_player.build_buildings[2] = 2;
    p.OnDistrictConstructed(&d, true);
    check(f.city.buildings.GetBuildingLocation(2) == f.p->index && !f.city.buildings.HasBuilding(1),
          "an unavailable minimum preserves a previous eligible selection");
    f.unchanged();
}

void wonder_boosts() {
    Fixture f;
    f.make().state.complete = true;
    f.config.eras = {{0x123400, 0}};
    f.techs.definitions = {{25, 0}};
    f.techs.eras = {{0, {0}}};
    Simulation::Test::SetResearchNodes(f.techs, {{0, true, 25 * 256}});
    f.techs.iteration = {GameCore::TechTypes{0}};
    f.techs.boosts = {{0, 40}};
    f.culture.definitions = {{20, 0}};
    f.culture.eras = {{0, {0}}};
    Simulation::Test::SetResearchNodes(f.culture, {{0, true, 20 * 256}});
    f.culture.iteration = {GameCore::CivicTypes{0}};
    f.culture.boosts = {{0, 40}};
    f.roster.techs = GameCore::Player::Techs{f.techs};
    f.roster.culture = GameCore::Player::Culture{f.culture};
    f.roster.techs.free_boost_wonder_era = f.roster.culture.free_civic_boost_wonder_era = 1;
    f.rows[0].rules.wonder = true;
    f.rows[0].tech_era = 0;
    f.player.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    f.signals.unit_ability_earned.Subscribe([&](const auto*, int) { f.unchanged(); });
    f.signals.building_constructed.Emit(&f.city, 0, f.p->index, false);
    check(f.roster.units.empty(), "building transfer grants neither units nor boosts");
    f.unchanged();
    f.signals.building_constructed.Emit(&f.city, 0, f.p->index, true);
    check(f.roster.units.size() == 1 && f.roster.techs.boost_triggered[0] &&
          f.roster.culture.boost_triggered[0] && f.gameplay.GetCallCount() == 2 &&
          f.gameplay.GetSeed() == 1413095023u, "technology and culture draw after the district grant");
}

void nested_signals() {
    Fixture f;
    auto& p = f.player;
    auto& d = f.make();
    f.types[1].requires_population = true;
    f.completions[2].definition_cost = 10;
    p.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    p.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(0), GameCore::DistrictTypes(1), GameCore::UnitPromotionClassTypes(4));
    p.ChangeSpecificDistrictGrantEnvoys(1, 3);
    std::vector<int> order;
    f.signals.unit_ability_earned.Subscribe([&](const auto* unit, int ability) {
        check(!ability && unit->GetLocation() == f.p->location, "unit placed before ability");
        order.push_back(1);
    });
    f.work.game_constructed = [&](int type, int plot, bool fresh) {
        check(type == 2 && plot == f.p->index && fresh, "strict minimum follows reference order");
        order.push_back(2);
    };
    f.active.observe_influence = [&](const auto&, Influence::Signal event) {
        if (event == Influence::Signal::InfluenceChanged) order.push_back(3);
    };
    f.signals.district_grants = [](auto&, auto*, bool) { throw std::runtime_error("duplicate district grant"); };
    f.signals.building_grants = [](auto&, auto*, int, int, bool) { throw std::runtime_error("duplicate building grant"); };
    d.SetComplete(true, true, &f.sites);
    check(order == std::vector{1, 1, 2, 3} && f.stats.GetNumUnitsConstructed(1) == 2 &&
          f.influence.GetTokensToGive() == 3 && f.city.buildings.HasBuilding(2),
          "district unit, nested building unit, completed building and specific envoys");
    f.unchanged();
}
} // namespace

static void archive_lifetime() {
    Simulation::Test::PlayerArchiveFixture sync;
    {
        GameCore::Player::Districts manager({}, {55}, nullptr, &sync);
        manager.AddDistrictCreateYield(GameCore::YieldTypes(3), GameCore::DistrictTypes(1), 9, false, false,
                                       GameCore::ImprovementTypes(-1));
        using Costs = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
        check(sync.active->owner == &manager && sync.active->header.m_typeName == "PlayerDistricts" &&
              sync.fields.size() == 13 && sync.fields.front().name == "m_iFreeBuildingWhenSpecialtyDistrictConstructed" &&
              sync.fields.back().name == "m_aUnlockCivics" &&
              sync.value<Costs>("m_aCurrentDistrictCost").at(0) == 55 &&
              &sync.value<eastl::vector<GameCore::Player::DistrictCreateYield>>("m_aCreationYields") ==
                  &manager.CreationYields(), "district archive owns costs and grants");
    }
    check(sync.valid && sync.detached && sync.released == 13 &&
          sync.ids == std::vector<std::uint64_t>{UINT32_MAX}, "district destructor calls Uninitialize before release");
}

int main() {
    archive_lifetime();
    try {
        record_defaults();
        counters();
        grant_modifiers();
        rejected();
        envoys();
        ability_grants();
        buildings();
        specialty();
        wonder_boosts();
        nested_signals();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
