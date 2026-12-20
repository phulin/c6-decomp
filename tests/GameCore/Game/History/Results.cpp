#include "GameCore/Game/History/Results.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::History;
namespace init = Simulation::Initialization;
namespace result = Simulation::RangedOperations;
namespace ops = Simulation::SkipTurn;

constexpr Hash formation = 0xa70fb69d, level = 0xb4184046, admiral = 0x921f308f,
               general = 0x37e51378, ordinary = 0xba979044, water = 0x4f0a785e;
constexpr Hash individual = 0xe6d72764;
constexpr PlotCoord source{0, 6}, event{6, 6};
using Extra = std::vector<std::pair<Hash, Id>>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Participant {
    GameCore::Unit::Instance& unit;
    Simulation::Movement::Unit& move;
    ops::Context context{};
    GameCore::Unit::Operations::Manager orders;
    TurnUnit turn{move, unit.health, unit.operations};
    UnitMaintenance maintenance{turn};
    bool promote = false, notice = false;
    GameCore::Unit::Experience experience;
    result::Actor actor{orders, maintenance, {experience}};

    Participant(init::GrantPlayer& roster, Id owner, PlotCoord plot, PlayerPromotions& promotions,
                ops::Effects& effects)
        : unit(roster.units.try_emplace(65536, owner, 3, 65536).first->second),
          move(roster.movement.units[unit.id]),
          orders{move, unit.operations, nullptr, context, effects},
          experience{unit, unit.health, promotions, promote, notice} {
        move.owner = context.owner = owner;
        context.unit_id = unit.id;
        move.type = unit.GetType();
        move.move_after_attacking = 1;
        move.activity = ops::awake;
        unit.operations.location = plot;
    }
};

struct Fixture : Test::ConstructionFixture, ops::Effects, Combat::HealthEffects {
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    GameCore::Game::Capabilities::Manager caps;
    TrainingDistricts districts{map, {}};
    TeleportOperations::World lookup{world, districts};
    GameCore::Game::DiplomaticRelations relations{2};
    Requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    GameCore::Game::History::Manager history{ages, lookup, queries};
    GameCore::Game::History::CombatOccurredMomentDispatcher dispatch{history};
    const std::vector<GameCore::Game::History::Moment>& list = history.GetMomentList();
    GameCore::Game::Signals& signals = game.GetSignals();
    PlayerPromotions promotions{gameplay, 5, {}, {}};
    Participant a{grants.State(0), 0, source, promotions, *this};
    Participant d{grants.State(1), 1, event, promotions, *this};
    GameCore::Combat::Results r{&a.actor, &d.actor, nullptr, event, result::Type::ranged};

    Fixture() {
        config.eras = {{1001, 0}};
        config.start_era = 1001;
        game.allocation = {0, 1};
        game.player_to_index.fill(-1);
        for (Id id : game.allocation) {
            game.player_to_index[id] = id;
            game.players[id].id = id;
            game.players[id].ever_alive = true;
            config.slots[id].level = init::major;
            processor.players[id].valid = processor.players[id].alive = true;
        }
        game.InitializeLists();
        ages.Reset();
        game.players[0].era = 2;
        game.players[1].era = 5;
        people.current_era = 0;
        caps.Initialize(Capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        // Scores observed in the archived 10,439-moment XP2 history.
        history.definitions[formation].era_score = 1;
        history.definitions[level].era_score = 3;
        history.definitions[general].era_score = 2;
        history.definitions[admiral].era_score = 2;
        history.definitions[ordinary].era_score = 0;
        history.definitions[water].era_score = 0;
        grants.types = {{GameCore::Utilities::MakeHash("UNIT_COMANDANTE_GENERAL")}, {GameCore::Utilities::MakeHash("UNIT_GREAT_GENERAL")},
                        {GameCore::Utilities::MakeHash("UNIT_GREAT_ADMIRAL")}, {1234}};
        grants.abilities.resize(4);
        grants.abilities[0].hash = GameCore::Utilities::MakeHash("ABILITY_GREAT_ADMIRAL_STRENGTH");
        grants.abilities[2].hash = GameCore::Utilities::MakeHash("ABILITY_COMANDANTE_AOE_STRENGTH");
        grants.abilities[3].hash = GameCore::Utilities::MakeHash("ABILITY_GREAT_GENERAL_STRENGTH");
        gameplay.Initialize(1234);
        map_rng.Initialize(4321);
    }

    void verify_rng() const {
        check(gameplay.seed == 1234 && !gameplay.calls && map_rng.seed == 4321 && !map_rng.calls,
              "history changed randomness");
    }
    void add(Hash id, Id type, Id person, PlotCoord where, Id owner = 0) {
        auto& unit = grants.State(owner).units.try_emplace(id, owner, type, id).first->second;
        unit.operations.location = where;
        unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(person), unit.GetGreatPerson().GetClass(), 0);
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void Kill(Combat::MeleeUnit& unit, bool delayed, Id killer) override {
        check(&unit == &d.unit.health && delayed && killer == 0, "delayed removal before signal");
        unit.delayed_death = d.unit.operations.delayed_death = true;
    }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
};

void initialize() {
    Fixture f;
    f.game.game_attached = false;
    check(f.dispatch.Initialize() && f.signals.combat_occurred.Empty(), "detached game");
    check(f.dispatch.general.unit == 1 && f.dispatch.general.ability == 3 &&
          f.dispatch.admiral.unit == 2 && f.dispatch.admiral.ability == 0 &&
          f.dispatch.comandante.unit == 0 && f.dispatch.comandante.ability == 2,
          "collection indices resolved even without a game");
    f.game.game_attached = true;
    check(f.dispatch.Initialize() && !f.signals.combat_occurred.Empty(), "attached game");
    f.add(1, 1, 17, source);
    f.a.unit.veteran.abilities = {0, 0, 0, 1};
    f.r.defense.SetFinalDamageTo(100);
    f.dispatch.general = {};
    f.signals.combat_occurred.Emit(f.r);
    check(f.list.size() == 2 && f.list[0].type == general, "captures indices by value");
    f.dispatch.Shutdown();
    check(f.signals.combat_occurred.Empty(), "unsubscribe dispatcher");
    f.grants.abilities.clear();
    f.grants.types.clear();
    check(f.dispatch.Initialize() && f.dispatch.general.unit == -1 && f.dispatch.general.ability == -1 &&
          f.dispatch.admiral.unit == -1 && f.dispatch.admiral.ability == -1 &&
          f.dispatch.comandante.unit == -1 && f.dispatch.comandante.ability == -1, "missing definitions");
    f.signals.combat_occurred.Emit(f.r);
    check(f.list.size() == 3 && f.list[2].type == ordinary, "missing definitions permit ordinary award");
    f.verify_rng();
}

void results() {
    Fixture f;
    auto& r = f.r;
    const auto run = [&] { f.dispatch.OnSignal(r); };
    r.defense.SetID({PlayerTypes(-1), 10, ComponentID::UNIT});
    run();
    r.defense.SetID({PlayerTypes(65), 10, ComponentID::UNIT});
    run();
    r.defense.SetID({PlayerTypes(1), 10, ComponentID::UNIT});
    f.game.player_to_index[1] = -1;
    run();
    f.game.player_to_index[1] = 1;
    f.processor.players[1].valid = false;
    run();
    f.processor.players[1].valid = true;
    r.attack.SetID({PlayerTypes(-1), 10, ComponentID::UNIT});
    run();
    check(f.list.empty(), "invalid player IDs, unmapped defender and missing live player");
    r.attack.SetID({PlayerTypes(0), 12, ComponentID::DISTRICT});
    r.attacker = nullptr;
    f.game.player_to_index[0] = -1;
    f.processor.players[1].alive = false;
    f.plot.terrain = 1;
    r.attack.SetFinalDamageTo(99);
    r.defense.SetFinalDamageTo(99);
    r.defense.SetMaxHitPoints(99);
    run();
    check(f.list.size() == 1 && f.list[0].type == ordinary && f.list[0].actor == 0 &&
          f.list[0].location == event && f.list[0].extra == Extra{{player_era, 2}, {other_player, 1},
                                                                  {0x569de29b, 5}},
          "only second mapping checked, district first, uses personal eras and constant threshold");
    r.attack.SetFinalDamageTo(100);
    run();
    r.attack.SetFinalDamageTo(0);
    r.defense.SetFinalDamageTo(101);
    run();
    f.plot.terrain = 0;
    run();
    check(f.list.size() == 4 && f.list[1].type == water && f.list[2].type == water &&
          f.list[1].extra == f.list[0].extra && f.list[3].type == ordinary,
          "either member at threshold on water, land always ordinary");
    r.SetLocation(PlotCoord::Default());
    run();
    check(f.list.size() == 4 && !f.scores.GetPlayerCurrentScore(0),
          "invalid event plot guard and zero-score records");
    f.verify_rng();
}

void ranks() {
    Fixture f;
    struct Case { Id source, target, difference, damage; Hash award; };
    constexpr Case rows[] = {
        {-1, 2, 1, 100, 0}, {0, -1, 0, 100, 0}, {0, 0, 0, 100, 0},
        {0, 1, 1, 100, formation}, {0, 2, 0, 100, formation}, {0, 3, 0, 100, formation},
        {1, 1, 1, 100, 0}, {1, 2, 0, 100, formation}, {1, 3, 0, 100, 0},
        {2, 1, 2, 100, level}, {0, 1, 2, 100, level}, {0, 1, 3, 99, 0},
        {-1, -1, 3, 101, level}
    };
    f.r.defense.SetMaxHitPoints(200);
    f.r.attack.SetFinalDamageTo(100);
    for (const auto& row : rows) {
        f.a.unit.military_formation = row.source;
        f.d.unit.military_formation = row.target;
        f.d.experience.level = f.a.experience.level + row.difference;
        f.r.defense.SetFinalDamageTo(row.damage);
        const auto before = f.list.size();
        f.dispatch.OnSignal(f.r);
        check(f.list.size() == before + 1 + bool(row.award) && f.list.back().type == ordinary,
              "one optional unit award before the result");
        if (row.award) {
            const auto& unit = f.list[before];
            check(unit.type == row.award && unit.actor == 0 && unit.location == source &&
                  unit.extra == Extra{{0xa136e882, 3}, {other_player, 1}},
                  "level precedence over rank, unit location and ordered metadata");
        }
    }
    f.r.defender = nullptr;
    const auto before = f.list.size();
    f.dispatch.OnSignal(f.r);
    check(f.list.size() == before + 1 && f.list.back().type == ordinary,
          "no rank or level award without a defending unit");
    f.verify_rng();
}

void people() {
    Fixture f;
    check(f.dispatch.Initialize(), "bind support rows");
    f.r.defense.SetFinalDamageTo(100);
    f.d.experience.level = 3;
    f.a.unit.veteran.abilities = {1, 0, 0, 0};
    f.add(1, 2, 12, {2, 6});
    f.add(0x90002, 2, 13, {15, 6});
    f.add(3, 2, 14, {1, 6});
    f.add(4, 2, 15, {3, 6});
    f.add(5, 2, 16, PlotCoord::Default());
    f.add(6, 2, 17, source, 1);
    f.add(7, 0, 18, source);
    f.add(8, 1, 19, {2, 6});
    GameCore::Game::History::Moment prior(admiral, 1, source, {{individual, 13}});
    f.history.HandleMoment(prior);
    check(f.list.size() == 1 && f.scores.GetPlayerCurrentScore(1) == 2, "other player's prior award");
    const auto expect = [&](Hash type, Id value) {
        const auto before = f.list.size();
        f.dispatch.OnSignal(f.r);
        check(f.list.size() == before + 2 && f.list[before].type == type &&
              f.list[before].GetExtraData(individual) == value && f.list.back().type == ordinary &&
              f.list[before].era_score == (type == level ? 3 : 2) && !f.list.back().era_score,
              "support class priority, nearest unused individual and level fallback");
    };
    expect(admiral, 13); // First at distance one by recycled slot, across the wrap.
    check(f.list[1].extra == Extra{{0xa136e882, 3}, {other_player, 1}, {individual, 13}},
          "individual stored last");
    expect(admiral, 14);
    expect(admiral, 12);
    expect(level, -1); // Distance three and invalid plots are excluded.
    f.a.unit.veteran.abilities = {0, 0, 1, 1};
    expect(general, 19);
    expect(level, -1); // General blocks the alternative even with no eligible General left.
    f.a.unit.veteran.abilities[3] = 0;
    expect(general, 18);
    f.a.unit.veteran.abilities = {1, 0, 1, 0};
    f.add(9, 2, 20, source);
    expect(general, 20); // The alternative inherited the Admiral ID.
    f.a.unit.veteran.abilities[3] = 1;
    f.add(10, 1, 21, {2, 6});
    expect(general, 21); // Distance resets on the second pass.
    f.a.unit.veteran.abilities = {1, 0, 0, 0};
    f.a.unit.operations.location = PlotCoord::Default();
    expect(level, -1);
    f.a.unit.operations.location = source;
    expect(admiral, 20); // Same ID was recorded under a different type.
    f.verify_rng();
}

void live() {
    Fixture f;
    GameCore::Map::Player::Visibility::Manager vision{f.game};
    f.game.local_observer = 0;
    vision.Initialize(16, 12, true, false);
    GameCore::Unit::Sight::Manager sight{f.grants, f.yields, vision};
    auto& moves = f.grants.State(0).movement;
    GameCore::Rules::Players::Shared::Instance placement{f.map, moves.formations[0], moves.units, 0, 0};
    GameCore::Combat::Manager combat{sight, f.gameplay, f, f, {},
        [&](const auto&) -> const GameCore::Rules::Players::Shared::Instance& { return placement; }, {}};
    GameCore::Game::Stats stats;
    combat.game_stats = &stats;
    VariantKeys keys;
    f.history.Initialize(keys);
    f.a.unit.veteran.abilities = {0, 0, 1, 0};
    f.add(1, 0, 44, source);
    f.r.defense.SetDamageTo(100);
    f.r.defense.SetFinalDamageTo(100);
    std::vector<Hash> order;
    const auto stop = f.signals.moment_recorded.Subscribe([&](Id id, Hash type, Id owner) {
        check(stats.GetNumUnitsKilled() == 1 && owner == 0 && id == Id(order.size()),
              "statistics precede recorded moments");
        order.push_back(type);
        if (id == 0) {
            f.plot.terrain = 1;
            f.game.players[1].era = 6;
        }
    });
    combat.effect = [&](result::Step step, const GameCore::Combat::Results& event) {
        if (step == result::Step::player_signal) {
            check(&event == &f.r && f.scores.GetPlayerCurrentScore(0) == 2 &&
                  order == std::vector<Hash>{general, water}, "score and both records before the player signal");
            order.push_back(0);
        }
    };
    combat.ResolveCombat(f.r);
    check(order == std::vector<Hash>{general, water, 0} &&
          f.list[0].GetExtraData(individual) == 44 && f.list[1].GetExtraData(0x569de29b) == 6,
          "reads event terrain and eras after recording the unit award");
    stop();
    f.history.Reset();
    check(!f.signals.combat_occurred.Empty(), "registry listener outlives moment reset");
    f.history.Uninitialize();
    check(f.signals.combat_occurred.Empty(), "shutdown removes the result listener");
    f.verify_rng();
}
} // namespace

int main() try {
    initialize();
    results();
    ranks();
    people();
    live();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
