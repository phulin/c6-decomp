#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "UnitOwnerFixture.hpp"
#include "GameCore/Game/Economic/Manager.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;
namespace uc = UnitCommands;
namespace ops = SkipTurn;
using Unit = GameCore::Unit::Instance;
using Hash = std::uint32_t;
constexpr Hash kill = 0x19d6e65c, transform = 0xa46efbb1, boost = 0xa3acd12f, envoy = 0xbd267d77, levy = 0xe6a84cbe,
               complete = 0xcc3352ac, destroy = 0x55fbb654, restore = 0x5fb835b2, raid = 0x9b988476,
               inspire = 0x5ea3895f, area = 0x2b5d4664, create = 0xdfda903b;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Activation final : ActivationEffects {
    bool processed = false;
    void Run(ActivationStep) override {}
    void CalculateScore(bool) override {}
    void ActivateAIControl(bool) override {}
    std::span<const Id> CityOrder() const override { return {}; }
    ActivationCity* FindCity(Id) override { return nullptr; }
    void ActivateCity(Id) override {}
    void TransferCityByCulturalIdentity(Id, int) override {}
    std::span<const Id> UnitOrder() const override { return {}; }
    void TurnStartCheck(Id) override {}
    void CheckPromoteNotification(Id) override {}
    bool& ProcessedTurn(Id) override { return processed; }
    void ReportAttacksRemaining(Id, int) override {}
    void ReportProcessedTurn(Id) override {}
    std::span<const Id> FormationOrder() const override { return {}; }
    void Send(Simulation::Movement::Event) override {}
};

struct Fixture : Test::ConstructionFixture, ops::Effects, Combat::HealthEffects {
    CityTransfer::World transfer{cities};
    GameCore::Game::HeroesManager heroes{transfer.pressure};
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World resources{builder, sight};
    GameCore::Unit::Manager lifetime{cities};
    Activation activation;
    GameCore::Player::TurnManager turns{grants.players.at(0).movement, activation};
    uc::HeroCommands bindings{heroes, relations};
    GameCore::XP2::Unit::Commands::Manager registry;
    ops::Context context{0, 0, 0, -1, 1, 8, 10, true, true, true, false, false, true, true, 1, 1};
    std::vector<Hash> events;
    Unit* hero;
    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, Initialization::major};
        config.slots[1] = GameCore::Configuration::Player::Instance{1, 2, 3, Simulation::Religion::minor_level};
        game.allocation = {0, 1};
        game.grants = &grants;
        game.local_observer = 0;
        processor.players[0].valid = processor.players[0].alive = true;
        processor.players[1].valid = processor.players[1].alive = true;
        sight.Initialize(16, 12, true, false);
        grants.types.resize(3);
        grants.types[0].combat = 20;
        grants.types[0].base_moves = 2;
        grants.types[1] = grants.types[2] = grants.types[0];
        grants.types[1].hash = GameCore::Utilities::MakeHash("UNIT_QUESTING_KNIGHT");
        grants.types[1].base_lifespan = 12;
        grants.types[2].layer = 1;
        grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
        gameplay.Initialize(127);
        heroes.world = &transfer;
        heroes.classes[1] = {};
        heroes.human.insert(0);
        transfer.lifetime = &lifetime;
        cities.yield_rules = &yields;
        bindings.health = this;
        bindings.resources = &resources;
        bindings.land = &world;
        bindings.turns[0] = &turns;
        registry.worlds.heroes = &bindings;
        registry.Initialize();
        hero = &add(0, p);
        context.unit_id = hero->id;
        context.visible_to_owner = [](const auto&) { return true; };
        hero->hero_class = 1;
        hero->health.hero = true;
        hero->health.combat = 40;
        hero->action_charges = 3;
        for (Hash hash : {kill, transform, boost, envoy, levy, complete, destroy, restore, raid, inspire, area, create}) {
            check(dynamic_cast<GameCore::Unit::Commands::HeroBaseHandler*>(registry.GetHandlerFromHash(hash)),
                  "bound native slot");
            heroes.commands.push_back({1, hash});
        }
    }
    Simulation::Movement::Unit& moving(const Unit& unit) {
        return grants.players.at(unit.owner).movement.units.at(unit.id);
    }
    Unit& add(int owner, const GameCore::Map::IInstance::Plot* where, int type = 0) {
        auto& unit = *grants.Create(owner, type);
        grants.Set(unit, where->location, false);
        auto& m = moving(unit);
        m.remaining_q8 = 512;
        m.activity = ops::awake;
        return unit;
    }
    bool order(Hash hash, const GameCore::Map::IInstance::Plot* where = nullptr, bool run = false,
               bool preview = false, uc::Values* results = nullptr) {
        GameCore::Unit::Commands::Request request;
        uc::Values input;
        if (where) input.scalars = {{UnitOperations::Key::x, where->location.x},
                                    {UnitOperations::Key::y, where->location.y}};
        check(registry.MakeRequest(hash, input, request), "request construction");
        GameCore::Unit::Operations::Manager operations{moving(*hero), hero->operations, nullptr, context, *this};
        uc::Actor actor{operations, *hero};
        const bool ok = registry.CanStart(actor, request, preview, results);
        if (run) registry.Execute(actor, request);
        return ok;
    }
    void Send(int, Simulation::Movement::Id, ops::Event event) override { events.push_back(Hash(event.type)); }
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
    void Kill(Combat::MeleeUnit& u, bool delay, int owner) override { lifetime.Kill(u, delay, owner); }
    void DamageChanged(const Combat::MeleeUnit&, int, int, int) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, int, int) override {}
};

template<class Handler>
void check_location(Fixture& fixture, Hash hash) {
    auto* handler = dynamic_cast<Handler*>(fixture.registry.GetHandlerFromHash(hash));
    check(handler && !Handler::GetParameters({}) && !Handler::EditParameters({}), "registered handler and empty payload");
    auto payload = handler->MakeParameters();
    auto* editable = Handler::EditParameters(payload);
    check(editable && editable == dynamic_cast<typename Handler::ClassParameters*>(payload.get()), "typed payload");
    editable->SetAsLocation({3, 4});
    const auto* read = Handler::GetParameters(payload);
    check(read == editable && editable->target == PlotCoord{3, 4} &&
          payload.use_count() == 1, "location accessor borrows the same payload");
}

void lifecycle() {
    Fixture f;
    check_location<GameCore::Unit::Commands::HeroKillWeakerUnit>(f, kill);
    check_location<GameCore::Unit::Commands::HeroNavalGoldRaid>(f, raid);
    check_location<GameCore::Unit::Commands::HeroRestoreUnitMoves>(f, restore);
    check_location<GameCore::Unit::Commands::HeroTransformUnit>(f, transform);
    auto& h = *f.hero;
    check(!f.heroes.CanStartCommand(kill, nullptr, ops::awake) &&
          !f.heroes.CanStartCommand(kill, &h, 0), "human activity gate");
    f.heroes.human.clear();
    check(f.heroes.CanStartCommand(kill, &h, 0), "AI activity exemption");
    f.heroes.commands.insert(f.heroes.commands.begin(), {1, kill, true});
    check(!f.order(kill, nullptr, false, true), "first matching passive wins even for exclusion");
    f.heroes.commands.front().passive = false;
    h.action_charges = 0;
    f.moving(h).remaining_q8 = 0;
    h.EditDynamicProperties()[kill].Set(f.processor.turn + 1);
    uc::Values results;
    check(!f.order(kill, nullptr, true) && f.order(kill, nullptr, false, true, &results) &&
          results.strings.at(0x87150719).size() == 4 && f.events.empty(), "preview accumulates reasons");
    f.config.eras = {{1, 3}};
    f.game.players[0].era = 0;
    using Boost = GameCore::Unit::Commands::HeroGrantRandomTechBoost;
    auto plain = Boost::Create(f.bindings);
    f.bindings.properties[0xa3acd12f] = {7, 100};
    auto scaled = Boost::Create(f.bindings);
    check(plain->GetHash() == 0xa3acd12f && plain->runtime_id == -1 &&
          plain->GetCurrentScaledValue(0, 203, false) == 203 &&
          scaled->GetCurrentScaledValue(0, 203, false) == 405,
          "random tech handler resolves progression at construction");
    auto& handler = dynamic_cast<GameCore::Unit::Commands::HeroBaseHandler&>(*f.registry.GetHandlerFromHash(raid));
    check(handler.GetCurrentScaledValue(0, 203, false) == 405 &&
          handler.GetCurrentScaledValue(-1, 203, true) == 203, "era scaling and five-point rounding");
}

void random_tech() {
    Fixture f;
    using Boost = GameCore::Unit::Commands::HeroGrantRandomTechBoost;
    constexpr Hash used = 0x75c9cf38;
    const auto request = Boost::MakeRequest(f.registry);
    check(request.runtime_id == 21 && !request.parameters && !request.from_user &&
          dynamic_cast<Boost*>(f.registry.GetHandlerFromHash(boost)), "registered default boost request");
    auto& own = f.cities.plots.at(f.neighbor(0)->index);
    own.city = true;
    own.owner = 0;
    own.purchased = f.city.key;
    f.defs.improvements = {{123}, {GameCore::Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP")}};
    f.other(4).improvement = 0;
    uc::Values empty;
    check(!f.order(boost, nullptr, true) && f.order(boost, nullptr, false, true, &empty) &&
          empty.strings.at(0x87150719) == std::vector<std::string_view>{"LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS"},
          "own city and unrelated improvement are ineligible");
    auto& foreign = f.cities.players[1].cities.try_emplace(17, WorkerCityID{1, 17},
        f.grants.State(1).religion).first->second;
    auto& site = f.cities.plots.at(f.neighbor(2)->index);
    site.city = true;
    site.owner = 1;
    site.purchased = foreign.key;
    auto& camp = f.other(1);
    camp.improvement = 1;
    camp.EditDynamicProperties()[used].Set(false);
    f.techs.definitions.assign(7, {100});
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}, {2}, {3}, {4}, {5}, {6}});
    f.techs.boosts = {{0, 50}, {1, 50}, {2, 50}, {3, 50}, {4, 50}, {5, 50}};
    f.techs.eras = {{5, {4, 1}}, {12, {2}}, {3, {0, 5, 6, 3}}};
    f.game.players.at(0).era = 2;
    auto& owner = f.grants.players.at(0);
    GameCore::Player::Techs techs{f.techs};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{f.defs.resources};
    PlayerUpkeep upkeep{f.techs, techs, owner.treasury, f.culture, owner.culture, influence, resources};
    f.game.players.at(0).upkeep = &upkeep;
    GameCore::Unit::Operations::Manager operations{f.moving(*f.hero), f.hero->operations, nullptr, f.context, f};
    uc::Actor actor{operations, *f.hero};
    const auto& handler = dynamic_cast<const Boost&>(*f.registry.GetHandlerFromHash(boost));
    check(handler.AnalyzePlotTarget(actor, *f.neighbor(0)) == 0x2dd33302 &&
          handler.AnalyzePlotTarget(actor, *f.neighbor(1)) == 0x4e5bd999 &&
          handler.AnalyzePlotTarget(actor, *f.neighbor(2)) == 0xda37b136, "native target results");
    techs.acquired[5] = true;
    f.gameplay.Initialize(1);
    check(f.order(boost) && f.gameplay.calls == 0 &&
          !foreign.GetDynamicProperties().FindVariant(used), "validation leaves flags and RNG alone");
    // Seed 1 draws index 1 from [4, 1, 0, 3], then index 1 from [4, 0, 3].
    const std::vector<bool> selected{true, true, false, false, false, false, false};
    check(f.order(boost, nullptr, true) && f.gameplay.seed == 2524885223u && f.gameplay.calls == 2 &&
          techs.boost_triggered == selected, "two draws in era collection order with stable removal");
    for (int id = 0; id < 7; ++id)
        check(techs.progress_q8[id] == (selected[id] ? 50 * 256 : 0), "live boost progress");
    const auto marked = [](const auto& target) {
        const auto* flag = target.GetDynamicProperties().FindVariant(used);
        return flag && *flag;
    };
    check(marked(foreign) && marked(camp) &&
          !f.city.GetDynamicProperties().FindVariant(used) && !f.other(2).GetDynamicProperties().FindVariant(used),
          "foreign city and camp use distinct property owners");
    check(f.hero->action_charges == 2 && !f.moving(*f.hero).remaining_q8 &&
          f.events == std::vector<Hash>{0xb2176dc4, 0xfc7db95e}, "base costs without extra hero event");
    f.moving(*f.hero).remaining_q8 = 512;
    uc::Values blocked;
    check(!f.order(boost, nullptr, true, false, &blocked) && f.hero->action_charges == 2 &&
          blocked.strings.at(0x87150719) == std::vector<std::string_view>{
              "LOC_UNITCOMMAND_FAILURE_HERO_USED_FEATURE", "LOC_UNITCOMMAND_FAILURE_HERO_USED_CITY"},
          "repeated use reports failures in direction order");
    f.other(3).improvement = f.other(5).improvement = 1;
    techs.boost_triggered[4] = true;
    uc::Values valid;
    check(f.order(boost, nullptr, true, false, &valid) && valid.strings.empty() &&
          techs.boost_triggered[3] && f.gameplay.seed == 662824084 && f.gameplay.calls == 3 &&
          marked(f.other(3)) && marked(f.other(5)), "mark both camps even with one boost left");
    f.moving(*f.hero).remaining_q8 = 512;
    f.other(4).improvement = 1;
    f.game.players.at(0).upkeep = nullptr;
    owner.techs.Reset(f.techs);
    owner.techs.boost_triggered.assign(7, true);
    check(f.order(boost, nullptr, true) && f.gameplay.calls == 3 && !f.hero->action_charges &&
          marked(f.other(4)), "empty pool still consumes target and charge");
}

void combat_targets() {
    Fixture f;
    auto* plot = f.neighbor(1);
    auto& ship = f.add(1, plot);
    f.moving(ship).domain = 0;
    auto& soldier = f.add(1, plot);
    check(!f.order(kill) && !f.order(raid) && !f.order(kill, plot), "peace blocks weaker targets");
    f.relations.war_types[0] = 0;
    uc::Values results;
    check(f.order(kill, nullptr, false, false, &results) &&
          results.arrays.at(0x7341ab55) == std::vector<int>{plot->index}, "target enumeration");
    check(f.order(kill, plot, true) && soldier.operations.IsDelayedDeath() &&
          !ship.operations.IsDelayedDeath() && f.hero->action_charges == 2 &&
          f.moving(*f.hero).remaining_q8 == 256, "same-domain preference and movement cost");
    check(f.events == std::vector<Hash>{0x58692e31, 0x81748a58, 0xb2176dc4, 0xfc7db95e},
          "kill and charge event order");
    check(!f.order(kill, plot), "one use per turn");
    ++f.processor.turn;
    check(f.order(kill, plot), "next turn");
    results = {};
    check(f.order(raid, nullptr, false, false, &results) && results.arrays.at(0x7341ab55) ==
          std::vector<int>{plot->index}, "naval search");
    check(f.order(raid, plot, true) && ship.health.damage == 50 &&
          f.grants.players.at(0).treasury.GetGoldBalance() == 200 * 256, "naval raid yield and damage");
}

void storm() {
    Fixture f;
    auto& friend_unit = f.add(0, f.neighbor(1));
    auto& enemy = f.add(1, f.neighbor(2), 2);
    f.relations.war_types[0] = 0;
    check(!f.order(area), "other layers alone cannot enable the storm");
    friend_unit.health.damage = 55;
    check(f.order(area, nullptr, true) && friend_unit.health.damage == 15 && enemy.health.damage == 40 &&
          !f.moving(*f.hero).remaining_q8 && f.hero->action_charges == 2, "storm crosses layers");
    check(f.events == std::vector<Hash>{0xef523425, 0xb085ed8d, 0x81748a58, 0xb2176dc4, 0xfc7db95e},
          "adjacent direction order");
}

void allies() {
    Fixture f;
    auto* target = f.neighbor(1);
    auto& friend_unit = f.add(0, target);
    auto& moving = f.moving(friend_unit);
    moving.remaining_q8 = moving.attacks_remaining = 0;
    f.hero->action_charges = 0;
    uc::Values results;
    check(f.order(restore, nullptr, false, false, &results) && results.arrays.at(0x7341ab55) ==
          std::vector<int>{target->index}, "restore search");
    check(f.order(restore, target, true) && moving.remaining_q8 == 512 && moving.attacks_remaining == 1 &&
          !f.hero->action_charges && !f.order(restore, target) && !f.order(restore), "restoration resets attacks without charges");
    f.hero->action_charges = 2;
    friend_unit.health.damage = 25;
    friend_unit.hero_class = 0;
    check(!f.order(transform) && !f.order(transform, target), "another hero cannot be transformed");
    friend_unit.hero_class = -1;
    results = {};
    check(f.order(transform, nullptr, false, false, &results) && results.arrays.at(0x7341ab55) ==
          std::vector<int>{target->index}, "transform search");
    check(f.order(transform, target, true), "questing knight transformation");
    const auto ids = f.grants.occupants.GetUnits(target->location);
    check(ids.size() == 1, "replaced unit on the same plot");
    const auto& knight = f.grants.players.at(0).units.at(ids.front().GetID());
    check(knight.type == 1 && knight.health.damage == 25 && knight.lifespan == 12 &&
          f.hero->action_charges == 1, "damage and definition lifespan");
}

void resources() {
    Fixture f;
    f.resources.resource_count = f.resources.land_resource_count = {0, 0, 0};
    f.defs.resources.resize(3);
    for (auto& def : f.defs.resources) {
        def.class_hash = 0xa3fcd07b;
        def.valid_terrains = {0};
    }
    f.defs.resources[0].frequency = 1;
    f.defs.resources[2].sea_frequency = 1;
    check(!f.order(create, nullptr, true), "owned plot");
    f.plot.owner = -1;
    f.plot.improvement = 0;
    check(!f.order(create), "improved plot");
    f.plot.improvement = -1;
    GameCore::Random expected = f.gameplay;
    const auto first = 90 + expected.Get(20);
    const auto last = 90 + expected.Get(20);
    const int selected = expected.Get(first + last) < first ? 0 : 2;
    check(f.order(create) && f.gameplay.calls == expected.calls - 3, "validation consumes no RNG");
    check(f.order(create, nullptr, true) && f.plot.resource == selected &&
          f.resources.resource_count[selected] == 1 && f.gameplay.seed == expected.seed &&
          f.gameplay.calls == expected.calls && f.hero->action_charges == 2, "ordered weights and selection");
    check(f.events == std::vector<Hash>{0x869c969e, 0x81748a58, 0xb2176dc4, 0xfc7db95e},
          "creation report order");
    f.moving(*f.hero).remaining_q8 = 512;
    auto& player = f.grants.players.at(0);
    check(f.order(inspire, nullptr, true) && f.plot.resource == -1 &&
          player.techs.overflow_q8 == 60 * 256 && player.culture.overflow_q8 == 50 * 256,
          "resource consumed before science and culture");
    f.moving(*f.hero).remaining_q8 = 512;
    GameCore::Game::Economic::Manager economy;
    economy.capability = [](Hash) { return true; };
    f.builder.economy.emplace(economy, -1, -1, 0, 0);
    f.resources.resource_count[2] = 1;
    (void)expected.Get(90 + expected.Get(20));
    check(f.order(create, nullptr, true) && f.plot.resource == 2 && f.gameplay.seed == expected.seed &&
          f.gameplay.calls == expected.calls, "economic mode skips absent resources before weight draws");
}

void districts() {
    Fixture f;
    auto& tile = f.cities.plots.at(f.p->index);
    tile.purchased = f.city.key;
    tile.owner = 0;
    tile.district = 1;
    PlotYield::DistrictState district{1};
    DistrictWork work{district, f.p->index, 83};
    ZoningDefinition zones[3]{};
    GameCore::Player::Districts zoning{zones, {0, 100, 100}};
    GameCore::City::Districts districts{zoning, f.yields, {&work}};
    f.plot.district = &district;
    f.queue.effects.districts = &districts;
    f.queue.districts_q8.resize(3);
    f.queue.district_multipliers_q8.assign(3, 256);
    f.queue.zoning_plots.assign(3, -1);
    f.queue.SetZoningPlot(1, f.p->index);
    f.hero->action_charges = 1;
    check(!f.order(complete), "completion requires two charges");
    f.hero->action_charges = 3;
    check(f.order(complete, nullptr, true) && work.IsComplete() && f.hero->action_charges == 1,
          "complete through live queue");
    f.moving(*f.hero).remaining_q8 = 512;
    check(!f.order(complete) && !f.order(destroy), "completed friendly district");
    tile.owner = 1;
    f.relations.war_types[0] = 1;
    f.city.buildings.entries[0].location = f.p->index;
    f.plot.wonder = 1;
    check(!f.order(destroy), "wonder protected");
    f.plot.wonder = -1;
    check(f.order(destroy, nullptr, true) && work.IsPillaged() &&
          f.city.buildings.GetBuildingLocation(0) == -1, "remove buildings and pillage district");
}

void himiko() {
    Fixture f;
    GameCore::Player::Diplomacy diplomacy[2];
    GameCore::Player::Influence influence[2];
    DismissalCommands::Player players[2];
    Influence::EnvoyOrders envoys{f.relations};
    envoys.alive = {0, 1};
    for (int i : {0, 1}) {
        diplomacy[i].player = i;
        f.relations.players[i] = &diplomacy[i];
        players[i].level = Influence::CivilizationLevel{i == 0, i != 0};
        const auto kind = i ? Influence::Kind::minor : Influence::Kind::major;
        envoys.players.emplace(i, Influence::EnvoyPlayer{influence[i], players[i], kind});
    }
    f.bindings.envoys = &envoys;
    f.relations.SetHasMet(0, 1, 1);
    check(!f.order(envoy), "no minor center");
    auto& minor = f.cities.players[1].cities.try_emplace(17, WorkerCityID{1, 17},
        f.grants.State(1).religion).first->second;
    auto& site = f.cities.plots.at(f.neighbor(2)->index);
    site.city = true;
    site.owner = 1;
    site.purchased = minor.key;
    f.relations.war_types[0] = 1;
    check(!f.order(envoy), "minor at war");
    f.relations.war_types[0] = -1;
    check(f.game.IsMinor(1), "minor configuration");
    check(f.order(envoy), "envoy admission");
    check(f.order(envoy, nullptr, true) && envoys.GetTokensReceived(1, 0) == 1, "free envoy");
    f.moving(*f.hero).remaining_q8 = 512;
    f.cities.plots.at(f.p->index).owner = 1;
    check(!f.order(levy), "requires suzerainty");
    players[1].suzerain = 0;
    check(!f.order(levy), "no eligible original military");
    auto& soldier = f.add(1, f.neighbor(3));
    f.moving(soldier).original_owner = 1;
    check(f.order(levy), "levy can start without an affordability test");
    players[1].counter = 0;
    check(!f.order(levy), "active levy");
}

void levy_execution() {
    owner_tests::Fixture f;
    f.config.slots[1].level = Simulation::Religion::minor_level;
    f.game.allocation = {0, 1};
    f.processor.players[0].alive = f.processor.players[1].alive = true;
    f.lifetime.at_war = [](int, int) { return false; };
    f.transfer.initialize = [&](int owner, PlotCoord location, Hash type, bool levied) {
        auto* unit = f.grants.InitUnit(owner, location, type);
        if (unit) unit->levied = levied;
        return unit;
    };
    const bool founders[2]{};
    DismissalCommands::State levies{f.transfer, founders};
    PlayerUnitProduction costs;
    costs.entries.resize(2);
    costs.entries[owner_tests::warrior].cost = 40;
    levies.players[0].stats = &f.stats;
    levies.players[0].production = &costs;
    levies.players[1].level = Influence::CivilizationLevel{false, true};
    levies.players[1].suzerain = 0;
    levies.purchase_percent = 25;
    levies.military_duration = 3;
    GameCore::Game::DiplomaticRelations relations{2};
    Influence::EnvoyOrders envoys{relations};
    GameCore::Player::Influence minor;
    envoys.players.emplace(1, Influence::EnvoyPlayer{minor, levies.players[1], Influence::Kind::minor});
    envoys.levies = &levies;
    CityTransfer::World transfer{f.cities};
    GameCore::Game::HeroesManager heroes{transfer.pressure};
    heroes.world = &transfer;
    heroes.classes[1] = {};
    heroes.commands.push_back({1, levy});
    uc::HeroCommands bindings{heroes, relations, &envoys};
    GameCore::XP2::Unit::Commands::Manager registry;
    registry.worlds.heroes = &bindings;
    registry.Initialize();
    GameCore::AI::ValueManager defs{{0,1,2,3,4,5}};
    GameCore::Map::Improvement::Yields yields{f.map, defs};
    f.cities.yield_rules = &yields;
    auto& hero = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    hero.hero_class = 1;
    hero.action_charges = 1;
    f.cities.plots.at(f.map.GetPlotIndex(owner_tests::center)).owner = 1;
    auto& other = *f.grants.InitUnit(1, owner_tests::warrior, {3, 4});
    f.moving(other).original_owner = 1;
    auto& gold = f.grants.players.at(0).treasury;
    gold.ChangeGoldBalance(256);
    const auto before = gold.GetGoldBalance();
    ops::Context context{0, hero.id, 0, -1, 1, 8, 10, true, true, true, false, false, true, true, 1, 1};
    GameCore::Unit::Operations::Manager operations{f.moving(hero), hero.operations, nullptr, context, f};
    uc::Actor actor{operations, hero};
    GameCore::Unit::Commands::Request request;
    check(registry.MakeRequest(levy, {}, request) && registry.CanStart(actor, request), "levy admission");
    registry.Execute(actor, request);
    check(levies.players[1].HasLevyActive() && gold.GetGoldBalance() == before &&
          !hero.action_charges && other.operations.IsDelayedDeath(), "cost credited before ordinary levy");
}
} // namespace

int main() {
    lifecycle();
    random_tech();
    combat_targets();
    storm();
    allies();
    resources();
    districts();
    himiko();
    levy_execution();
}
