#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/History/Units.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::History;
namespace init = Initialization;
using Unit = GameCore::Unit::Instance;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{game, people, techs, culture, scores};
    GameCore::Game::Capabilities::Manager caps;
    TrainingDistricts districts{map, {}};
    TeleportOperations::World lookup{world, districts};
    GameCore::Game::DiplomaticRelations relations{3};
    Requirements::RelationQueries queries{relations, processor.turn, {}, {}};
    GameCore::Game::History::Manager history{eras, lookup, queries};
    GameCore::Game::History::UnitCreatedMomentDispatcher unitCreated{history};
    GameCore::Game::History::UnitPromotedMomentDispatcher unitPromoted{history};
    GameCore::Game::History::UnitArmyFormedMomentDispatcher armyFormed{history};
    GameCore::Game::History::UnitCorpsFormedMomentDispatcher corpsFormed{history};
    GameCore::Game::History::HeroCreated heroCreated{history};
    GameCore::Game::History::HeroExpired heroExpired{history};
    GameCore::Game::History::UnitTourismBombMomentDispatcher concert{history};
    const std::vector<GameCore::Game::History::Moment>& list = history.GetMomentList();
    GameCore::Game::Signals& signals = game.GetSignals();
    std::array<TrainingDefinition, 4> definitions{};
    GameCore::Player::Congress delegate{};
    std::array<Stats::UnitDefinition, 4> rows{};
    GameCore::Player::Stats stats{grants.State(0).treasury, delegate, {}, {}, rows};
    CityTraining training{grants, stats, 0, 42, city.GetLocation(), &cities};
    Fixture() {
        config.eras = {{1001, 0}, {1002, 1}};
        config.start_era = 1001;
        game.allocation = {0, 1, 2};
        game.grants = &grants;
        grants.types.resize(definitions.size());
        for (Id id : game.allocation) {
            game.players[id].id = id;
            game.players[id].era = 1;
            config.slots[id].level = init::major;
            processor.players[id].valid = processor.players[id].alive = true;
            grants.State(id).build_units = {0, 1, 2, 3};
        }
        for (Id i = 0; i < 4; ++i) {
            auto& type = grants.types[i];
            type.domain = definitions[i].domain = i < 3 ? i : 2;
            type.hash = definitions[i].hash = i == 3 ? GameCore::Utilities::MakeHash("UNIT_SPY") : 0x10100 + i;
            type.base_moves = 2;
        }
        signals.unit_definitions = definitions;
        stats.player = &grants.State(0);
        grants.plot = [](const Unit&, const GameCore::Map::IInstance::Plot&) { return init::PlacementPlot{}; };
        game.InitializeLists();
        processor.turn = 9;
        eras.Reset();
        people.current_era = 0;
        caps.Initialize(Capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        gameplay.Initialize(17);
        map_rng.Initialize(29);
    }
    void define(std::initializer_list<Hash> types) {
        for (Hash type : types) history.definitions[type].era_score = 1;
    }
    void verify() const {
        check(gameplay.seed == 17 && !gameplay.calls && map_rng.seed == 29 && !map_rng.calls,
              "unexpected RNG consumption");
    }
    void expect(std::initializer_list<Hash> types) const {
        check(list.size() == types.size(), "moment count");
        std::size_t i = 0;
        for (Hash type : types) check(list.at(i++).type == type, "moment type or order");
    }
};

void subscriptions() {
    Fixture f;
    auto& s = f.signals;
    const auto subscriptions = [&](bool empty) {
        check(s.unit_created.Empty() == empty && s.unit_promoted.Empty() == empty &&
              s.unit_army_formed.Empty() == empty && s.unit_corps_formed.Empty() == empty &&
              s.hero_created.Empty() == empty && s.hero_expired.Empty() == empty &&
              s.unit_tourism_bomb.Empty() == empty, "dispatcher registration");
    };
    f.game.game_attached = false;
    check(f.unitCreated.Initialize() && f.unitPromoted.Initialize() && f.unitPromoted.spy == 3 &&
          f.armyFormed.Initialize() && f.corpsFormed.Initialize() && f.heroCreated.Initialize() &&
          f.heroExpired.Initialize() && f.concert.Initialize(), "detached initializes without listening");
    subscriptions(true);
    f.game.game_attached = true;
    VariantKeys keys;
    f.history.Initialize(keys);
    subscriptions(false);
    f.history.Uninitialize();
    subscriptions(true);
    f.grants.types.pop_back();
    check(f.unitPromoted.Initialize() && f.unitPromoted.spy == -1, "missing spy row");
    f.verify();
}

void created() {
    Fixture f;
    f.define({0x69770679, 0x60c5d5f2, 0xdcff48fb, 0x1269d6e0, 0x08ac7f62, 0x34c90daf, 0x3f0506ae});
    const Id special[] = {11}, ordinary[] = {12};
    f.history.traits[0] = {special, ordinary};
    f.history.traits[1] = {ordinary, special};
    f.history.traits[2] = {special, {}};
    f.definitions[0].trait = 11;
    f.definitions[0].strategic_resource = f.definitions[1].strategic_resource = 7;
    f.definitions[2].strategic_resource = 8;
    check(f.unitCreated.Initialize(), "created subscribed");
    Unit unit{0, 0, 81};
    unit.operations.location = {3, 7};
    f.unitCreated.OnSignal(nullptr, nullptr);
    f.game.game_attached = false;
    f.unitCreated.OnSignal(&unit, nullptr);
    f.game.game_attached = true;
    f.game.players[0].scratch = true;
    f.unitCreated.OnSignal(&unit, nullptr);
    f.game.players[0].scratch = false;
    unit.levied = true;
    f.unitCreated.OnSignal(&unit, nullptr);
    unit.levied = false;
    unit.hero_class = 0;
    f.unitCreated.OnSignal(&unit, nullptr);
    unit.hero_class = -1;
    unit.type = -1;
    f.unitCreated.OnSignal(&unit, nullptr);
    f.expect({});
    unit.type = 0;
    f.unitCreated.OnSignal(&unit, &f.city);
    f.signals.unit_created.Emit(&unit, nullptr);
    f.expect({0x69770679, 0x60c5d5f2, 0x1269d6e0});
    using Fields = std::vector<std::pair<Hash, Id>>;
    check(f.list[0].extra == Fields{{0xa136e882, 0}} &&
          f.list[1].extra == Fields{{0xa136e882, 0}, {0x3bda8bb9, 7}} &&
          f.list[2].extra == Fields{{0xa136e882, 0}, {0x4de4292b, 1}} &&
          f.list[2].location == unit.GetLocation() && f.scores.GetPlayerCurrentScore(0) == 3,
          "independent trait, resource and domain branches in order");
    unit.owner = 1;
    for (int i = 0; i < 2; ++i) f.unitCreated.OnSignal(&unit, nullptr);
    unit.type = 1;
    f.unitCreated.OnSignal(&unit, nullptr);
    unit.owner = 0;
    f.unitCreated.OnSignal(&unit, nullptr);
    f.unitCreated.OnSignal(&unit, nullptr);
    f.expect({0x69770679, 0x60c5d5f2, 0x1269d6e0, 0x69770679, 0xdcff48fb, 0x08ac7f62,
              0x34c90daf, 0x3f0506ae});
    unit.owner = 2;
    unit.type = 0;
    f.grants.State(2).build_units[0] = 1;
    f.unitCreated.OnSignal(&unit, nullptr);
    check(f.list.size() == 9 && f.list.back().type == 0x08ac7f62, "leader missing and replacement blocked");
    unit.type = 2;
    f.unitCreated.OnSignal(&unit, nullptr);
    check(f.list.size() == 10 && f.list.back().type == 0x60c5d5f2 &&
          f.list.back().GetExtraData(0x3bda8bb9) == 8, "new strategic resource even for land unit");
    f.verify();
}

void creation_order() {
    Fixture f;
    f.define({0x1269d6e0});
    VariantKeys keys;
    f.history.Initialize(keys);
    f.grants.plot = [](const Unit&, const GameCore::Map::IInstance::Plot&) { return init::PlacementPlot{.water = true}; };
    auto* unit = f.grants.InitUnit(0, {4, 4}, f.grants.types[0].hash);
    check(unit && unit->GetLocation() == PlotCoord{4, 4} && f.list.size() == 1 &&
          !f.list.front().location.IsValid(), "allocation signal precedes placement");
    f.verify();
}

void promoted() {
    Fixture f;
    f.define({0x078c91b9, 0xdf3ac57b, 0x382c8608, 0xa91f8d0f});
    check(f.unitPromoted.Initialize() && f.unitPromoted.spy == 3, "spy lookup");
    GameCore::Game::History::Moment name;
    std::string copied = "Echo";
    name.SetUnitCitizenName(copied);
    copied.clear();
    check(name.unit_citizen_name == "Echo", "copied name");
    name.SetUnitCitizenName({});
    check(name.unit_citizen_name.empty(), "clear name");
    Unit unit{0, 2, 3};
    unit.operations.location = {4, 8};
    unit.veteran_name = "Echo";
    f.unitPromoted.OnUnitPromoted(nullptr, 5);
    f.unitPromoted.OnUnitPromoted(&unit, 4);
    f.unitPromoted.OnUnitPromoted(&unit, 6);
    f.unitPromoted.OnUnitPromoted(&unit, 5);
    f.signals.unit_promoted.Emit(&unit, 5);
    unit.owner = 1;
    f.unitPromoted.OnUnitPromoted(&unit, 5);
    unit.type = 3;
    f.unitPromoted.OnUnitPromoted(&unit, 5);
    f.unitPromoted.OnUnitPromoted(&unit, 4);
    const std::string names[] = {"Nova"};
    f.signals.citizen_names = names;
    unit.citizen_name = 0;
    f.unitPromoted.spy = -1;
    f.signals.unit_promoted.Emit(&unit, 4);
    unit.citizen_name = -1;
    unit.veteran_name.clear();
    f.signals.unit_promoted.Emit(&unit, 4);
    f.expect({0x078c91b9, 0xdf3ac57b, 0x078c91b9, 0x382c8608, 0xa91f8d0f, 0xa91f8d0f});
    check(!f.list[0].location.IsValid() && f.list[0].unit_citizen_name.empty() &&
          f.list[3].unit_citizen_name == "Echo" && f.list[3].GetExtraData(0xa136e882) == 3 &&
          f.list[4].unit_citizen_name == "Nova" && f.list[5].unit_citizen_name.empty(),
          "spy name source and captured definition");
    f.verify();
}

void formations() {
    Fixture f;
    f.define({0x88d28840, 0x5c0637b2, 0x73bd1a0c, 0x356a7e0e,
              0x789f7c18, 0x660e4c26, 0x21c8f156, 0xc533751e});
    check(f.armyFormed.Initialize() && f.corpsFormed.Initialize(), "formation listeners");
    f.armyFormed.OnSignal(nullptr);
    f.corpsFormed.OnSignal(nullptr);
    Unit unit{0, 0, 7};
    unit.operations.location = {4, 1};
    for (Id type : {0, 1})
        for (Id player : {0, 0, 1, 1}) {
            unit.type = type;
            unit.owner = player;
            f.armyFormed.OnSignal(&unit);
            f.corpsFormed.OnSignal(&unit);
        }
    f.expect({0x88d28840, 0x789f7c18, 0x5c0637b2, 0x660e4c26,
              0x73bd1a0c, 0x21c8f156, 0x356a7e0e, 0xc533751e});
    check(!f.list[2].location.IsValid() && f.list[2].actor == 1 &&
          f.list[5].GetExtraData(0xa136e882) == 1, "domain zero alone selects naval formations");
    f.history.Reset();
    auto* live = f.grants.Create(0, f.grants.types[2].hash, 42);
    check(live, "formation producer unit");
    f.grants.State(0).movement.units.at(live->id).domain = 0;
    std::string order;
    f.training.formation_report = [&](Hash, const auto&) { order += 'R'; };
    f.signals.moment_recorded.Subscribe([&](Id, Hash, Id) { order += 'M'; });
    f.training.formation_signal = [&](const auto&) { order += 'S'; };
    for (Id rank : {0, 1, 1, 2, 2}) f.training.SetMilitaryFormation(*live, rank);
    f.expect({0x789f7c18, 0x88d28840});
    check(order == "RMSRMS" && f.list[0].GetExtraData(0xa136e882) == 2, "live domain, reports then signals");
    f.verify();
}

struct HeroFixture : Fixture {
    CityTransfer::World transfer{cities};
    Simulation::Components::Context hero_context;
    Simulation::Components::Game parent{hero_context, {}};
    GameCore::Game::HeroesManager heroes{transfer.pressure};
    PlayerEffects::Grants projects{game.players[0]};
    HeroFixture() {
        caps.Initialize(Capabilities::Rules{{capability, subscription_capability, 0x82ef2304u}});
        heroes.classes[6].unit = 2;
        heroes.world = &transfer;
        heroes.Initialize(&parent);
        heroes.players.try_emplace(0, heroes, 0, projects, stats).first->second.Initialize(game.players[0]);
        city.gold.unit_faith.resize(definitions.size());
        define({0x29e380a0, 0xf2084e48, 0xa643863a, 0x8e842ff9, 0x53fde071, 0x25f6750a,
                0x1269d6e0, 0x08ac7f62, 0x34c90daf});
    }
};

void hero_events() {
    HeroFixture f;
    check(f.heroCreated.Initialize() && f.heroExpired.Initialize(), "hero registration");
    Unit unit{0, 0, 63};
    unit.operations.location = {7, 3};
    f.heroCreated.OnSignal(nullptr, 6);
    f.heroCreated.OnSignal(&unit, -1);
    f.heroExpired.OnSignal(nullptr, 6);
    f.heroExpired.OnSignal(&unit, 3);
    f.expect({});
    f.heroCreated.OnSignal(&unit, 6);
    f.signals.hero_created.Emit(&unit, 6);
    f.stats.constructed[2] = 1;
    unit.type = 1;
    f.heroCreated.OnSignal(&unit, 6);
    f.heroCreated.OnSignal(&unit, 6);
    f.heroExpired.OnSignal(&unit, 6);
    f.signals.hero_expired.Emit(&unit, 6);
    f.expect({0xa643863a, 0x1269d6e0, 0x8e842ff9, 0x29e380a0, 0xf2084e48, 0x53fde071, 0x25f6750a});
    check(f.list[0].GetExtraData(0x73ce4e3b) == 6 && f.list[0].location == unit.GetLocation() &&
          f.list[1].GetExtraData(0xa136e882) == 0 && f.list[1].GetExtraData(0x4de4292b) == 1 &&
          f.list[6].GetExtraData(0x73ce4e3b) == 6 && f.list[6].location == unit.GetLocation(),
          "recall uses class reference, naval record uses actor type, no air bonus");
    unit.owner = 1;
    f.heroExpired.OnSignal(&unit, 6);
    check(f.list.back().actor == 1 && f.list.back().type == 0x53fde071, "first expiry per player");
    f.verify();
}

void hero_producers() {
    HeroFixture f;
    VariantKeys keys;
    f.history.Initialize(keys);
    PlayerUnitProduction costs;
    costs.entries.resize(f.definitions.size());
    UnitTraining rules{f.definitions, costs, &f.city.city};
    rules.creation = &f.training;
    const PlotCoord where{7, 3};
    std::string order;
    f.signals.unit_created.Subscribe([&](auto* unit, const auto*) {
        check(unit && !unit->GetLocation().IsValid() && unit->hero_class == 6, "early hero");
        order += 'A';
    });
    f.heroes.initialized_signal = [&](auto&, Id) {
        check(f.stats.GetNumUnitsConstructed(2) == 0 && f.list.size() == 1, "hero before statistics");
        order += 'H';
    };
    f.signals.unit_initialized.Subscribe([&](auto* unit, const auto* city) {
        check(unit->GetLocation() == where && city == &f.city, "placed hero");
        order += 'I';
    });
    auto* unit = f.training.CreateUnit(&rules, nullptr, 2, where, 0, false);
    check(unit && order == "AHI" && f.stats.GetNumUnitsConstructed(2) == 1 &&
          f.list[0].location == where, "post-placement hero signal");
    constexpr Hash lifespan = 0xb16c65f9;
    f.heroes.OnUnitPropertyChanged(nullptr, lifespan);
    f.heroes.OnUnitPropertyChanged(unit, lifespan);
    unit->properties[lifespan].Set(1);
    f.heroes.OnUnitPropertyChanged(unit, lifespan);
    unit->properties[lifespan].Set(-1);
    f.heroes.OnUnitPropertyChanged(unit, lifespan);
    unit->properties[lifespan].Set(0);
    f.heroes.OnUnitPropertyChanged(unit, 0);
    Unit other{0, 2, 13};
    other.properties[lifespan].Set(0);
    f.heroes.OnUnitPropertyChanged(&other, lifespan);
    f.expect({0xa643863a});
    f.heroes.OnUnitPropertyChanged(unit, lifespan);
    f.expect({0xa643863a, 0x53fde071});
    f.verify();
}

struct Effects final : SkipTurn::Effects, Combat::HealthEffects {
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, SkipTurn::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void Kill(Combat::MeleeUnit&, bool, Id) override {}
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
};

struct Participant {
    Unit unit;
    Simulation::Movement::Unit mover{};
    SkipTurn::Context context{};
    Effects effects{};
    GameCore::Unit::Operations::Manager orders{mover, unit.operations, nullptr, context, effects};
    TurnUnit turn{mover, unit.health, unit.operations};
    UnitMaintenance upkeep{turn};
    bool ready = true, notify = false;
    PromotionUnitType types[3]{{}, {}, {3, 0}};
    PromotionType choices[1]{{3}};
    PlayerPromotions promotions;
    GameCore::Unit::Experience xp{unit, unit.health, promotions, ready, notify};
    RangedOperations::Actor actor{orders, upkeep, {xp}};
    Participant(Fixture& f, Id owner) : unit{owner, 2, 8}, promotions{f.gameplay, 5, types, choices} {}
};

void promotion_command() {
    Fixture f;
    f.define({0x078c91b9});
    check(f.unitPromoted.Initialize(), "command listener");
    Participant p{f, 0};
    UnitCommands::Promotions command{p.xp, p.effects, 0};
    command.signals = &f.signals;
    UnitCommands::Actor actor{p.orders, p.unit, &command};
    p.xp.level = 4;
    command.Promote(actor, -1);
    check(f.list.empty() && p.ready, "invalid promotion sends no level");
    command.level_changed = [&](Id level) { check(level == 5 && f.list.size() == 1, "level after signal"); };
    command.Promote(actor, 0);
    f.expect({0x078c91b9});
    f.verify();
}

void hero_results() {
    HeroFixture f;
    check(f.heroExpired.Initialize(), "hero result listener");
    Participant a{f, 0}, b{f, 1};
    GameCore::Combat::Results result{&a.actor, &b.actor, nullptr, {3, 2}};
    auto& manager = f.heroes;
    manager.OnCombatOcurred({});
    manager.OnCombatOcurred(result);
    b.unit.hero_class = 6;
    manager.OnCombatOcurred(result);
    b.unit.health.damage = b.unit.health.max_damage;
    a.unit.hero_class = 6;
    manager.OnCombatOcurred(result);
    f.expect({});
    result.SetDamageTo(RangedOperations::Slot::defender, 17);
    result.SetFinalDamageTo(RangedOperations::Slot::defender, 100);
    auto& ability = a.unit.properties[0xf989c41b];
    ability.type = 1;
    ability.bits = 256;
    manager.OnCombatOcurred(result);
    ability.type = 20;
    ability.bits = std::uint64_t{1} << 32;
    auto& roster = f.grants.State(0);
    roster.CreateAt(a.unit.id);
    f.grants.State(1).CreateAt(b.unit.id);
    manager.OnCombatOcurred(result);
    check(roster.units.size() == 1 && f.list.empty(), "attacker takes priority and cannot resurrect a hero");
    b.unit.hero_class = -1;
    f.signals.combat_occurred.Emit(result);
    check(roster.units.size() == 2 && f.stats.GetNumUnitsConstructed(2) == 1, "resurrection through combat signal");
    b.unit.hero_class = 6;
    a.unit.hero_class = -1;
    manager.OnCombatOcurred(result);
    a.unit.hero_class = 6;
    a.unit.health.damage = a.unit.health.max_damage;
    manager.OnCombatOcurred(result);
    f.expect({0x53fde071, 0x53fde071});
    check(f.list[0].actor == 1 && f.list[1].actor == 0, "defender then attacker");
    f.verify();
}

void concerts() {
    Fixture f;
    f.define({0x5da58aee, 0x544219bf});
    check(f.concert.Initialize(), "concert listener");
    Unit band{1, 2, 7};
    band.operations.location = {4, 4};
    f.city.name = "Harbor";
    f.concert.OnSignal(nullptr, f.p->location, 50, 1);
    f.concert.OnSignal(&band, init::invalid, 50, 1);
    f.concert.OnSignal(&band, f.p->location, 0, -1);
    f.signals.unit_tourism_bomb.Emit(&band, {4, 5}, 10, 0);
    band.owner = 2;
    f.plot.city_id = UINT32_MAX;
    f.signals.unit_tourism_bomb.Emit(&band, f.p->location, 12, 4);
    f.signals.unit_tourism_bomb.Emit(&band, {4, 5}, 12, 4);
    f.expect({0x5da58aee, 0x544219bf});
    check(f.list[0].location == f.p->location && f.list[0].GetCityName() == "Harbor" &&
          f.list[0].GetExtraData(0xa136e882) == 2 && f.list[0].actor == 1 &&
          f.list[1].GetCityName().empty() && f.list[1].actor == 2, "venue city and owner");
    f.history.Reset();
    f.game.map = nullptr;
    f.concert.OnSignal(&band, {4, 5}, -1, -1);
    check(f.list.size() == 1 && f.list[0].GetCityName().empty(), "missing map still records");
    f.verify();
}
} // namespace

int main() {
    subscriptions();
    created();
    creation_order();
    promoted();
    formations();
    hero_events();
    hero_producers();
    promotion_command();
    hero_results();
    concerts();
    std::cout << "history unit dispatchers passed\n";
}
