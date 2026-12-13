#include "c6/eras.hpp"
#include "c6/player_events.hpp"
#include "c6/game_components.hpp"
#include "c6/world_turn.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {

using namespace c6;
using namespace c6::eras;
namespace init = c6::initialization;
using Ids = std::vector<Int>;
using Reports = std::vector<std::tuple<Hash, Int, std::optional<Int>>>;
constexpr Hash ancient = 0x3000, classical = 0x4000, medieval = 0x5000;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture : init::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map;
    init::Initializer game{config, processor, gameplay, map, *this};
    great_people::GreatPeople people;
    research::GameTechs tech;
    civics::GameCulture civics;
    score::Eras scores;
    GameEras world{game, people, tech, civics, scores};
    PlayerEras player{world, 0};
    std::vector<std::tuple<init::Step, Int, Int>> steps;
    Reports reports;
    Ids agendas;

    Fixture() {
        config.start_era = ancient;
        config.start_eras = {{ancient, -4000}};
        config.eras = {{classical, 1}, {ancient, 0}, {medieval, 2}, {0x6000, 1}};
        config.turn_from_date = [](auto...) { return 4; };
        people.eras = {{1, 0}, {0, 0}, {2, 0}, {1, 0}};
        world.durations = {{40, 60}, {40, 60, -3}, {}, {40, 60}};
        world.effects.report = [&](Hash type, Int first, std::optional<Int> second) {
            reports.emplace_back(type, first, second);
        };
        game.lists.majors = {1, 0};
        for (Int id : game.lists.majors) {
            processor.players[id].alive = processor.players[id].major = true;
            game.players[id].era = 1;
        }
        processor.players[0].human = true;
        world.Reset();
    }

    void Run(init::Step step, Int id, Int arg) override {
        steps.emplace_back(step, id, arg);
        if (step == init::Step::player_era_signal) {
            check(game.players[id].era == arg && player.GetGameEra() == -1, "activation signal order");
            world.SetCurrentEra(0, 88);
        }
    }
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return -1; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda& row, Int id) override {
        check(id == -1 && world.GetCurrentEra() == 1 && world.HasGoldenAge(0), "agenda order");
        agendas.push_back(row.era);
        (void)gameplay.Get(8);
    }
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
};

void TestConstruction() {
    Fixture f;
    f.people.current_era = f.tech.current_era = f.civics.current_era = 2;
    auto ages = GameEras::Construct(f.game, f.people, f.tech, f.civics, f.scores);
    check(ages.GetCurrentEra() == -1 && f.tech.current_era == -1 && f.civics.current_era == -1 &&
          ages.start_turn == -1 && ages.countdown == -1 && !ages.player_eras_changed &&
          !ages.thresholds_calculated && ages.golden.empty() && ages.dark.empty() &&
          ages.credits.empty() && ages.always_allowed.empty() && ages.older_scores.empty() &&
          ages.choices.empty() && ages.thresholds.empty() && ages.previous_thresholds.empty() &&
          ages.listeners.handles.empty() && f.scores.current.empty() && f.scores.previous.empty() &&
          f.scores.extra_per_pride_moment.empty() && f.scores.minimum_for_extra.empty(),
          "construction precedes per-player allocation");
    check(ages.EditParent() == &f.game && ages.GetParent() == &f.game, "bound game parent");
    components::Context context;
    components::Game registry(context, {});
    check(!GameEras::Get(registry), "missing era component");
    registry.AddComponent(std::make_unique<components::Component>(), "Other");
    registry.AddComponent(std::make_unique<components::ErasComponent>(ages), "GameEras");
    registry.eras_index = 1;
    check(GameEras::Get(registry) == &ages, "registered game era manager");
    EraSignals signals;
    ages.SubscribeToSignals(signals);
    registry.UninitializeComponents();
    check(signals.tech_boost.Empty() && ages.listeners.handles.empty(), "game teardown releases era signals");

    f.game.players[1].game_era = 3;
    auto player = PlayerEras::Construct(ages, 1);
    check(player.id == 1 && player.archive_id == UINT32_MAX && player.GetGameEra() == -1 &&
          player.GetEra() == -1 && f.game.players[0].era == 1, "only the selected player starts without eras");
    check(PlayerEras::Construct(ages, -1).id == -1, "absent player parent");
    f.game.scratch_player.era = 8;
    check(PlayerEras::Construct(ages, f.game.scratch_id).GetEra() == -1, "scratch player parent");

    PlayerChoices original;
    original.available = {2, 1};
    original.compliments = {3, 3};
    original.active = {7};
    original.remaining = -2;
    PlayerChoices copy(original);
    original.Reset();
    check(copy.available == Ids{2, 1} && copy.compliments == Ids{3, 3} &&
          copy.active == Ids{7} && copy.remaining == -2, "independent copied choices");
    PlayerChoices moved(std::move(copy));
    check(moved.available == Ids{2, 1} && moved.compliments == Ids{3, 3} &&
          moved.active == Ids{7} && moved.remaining == -2 && copy.remaining == -2,
          "move transfers each list and copies remaining count");
}

void TestEmergencyGold() {
    Fixture f;
    components::EconomicRules rules;
    const auto gold = [&](Int rate) { return rules.GetGoldPerPlayerForEmergency(f.world, rate); };
    f.people.current_era = -1;
    check(!gold(35), "no world era");
    f.people.current_era = 8;
    check(!gold(35), "missing definition");
    f.people.current_era = 0;
    check(gold(35) == 35 * 256, "chronology one at index zero");
    f.people.current_era = 1;
    check(!gold(35), "chronology zero at index one");
    f.people.current_era = 2;
    check(gold(35) == 70 * 256 && gold(-3) == -6 * 256 && gold(INT32_MAX) == -512,
          "signed whole product converted to Q8 with wrap");
}

void TestScoreModifiers() {
    Fixture f;
    auto& w = f.world;
    auto& words = f.scores.current[1].modifiers;
    const auto verify = [&](auto effect, Int write, Int read, auto change, auto get) {
        words.fill(0);
        Ids deltas;
        f.scores.report = [&](Int player, Int delta) {
            check(player == 1, "only the valid player reports");
            deltas.push_back(delta);
        };
        check(effect.Initialize() && !effect.amount && effect.Initialize(-257) &&
              effect.amount == -2, "zero default and signed Q8");
        f.game.game_attached = false;
        check(!effect.Apply(w, 1) && !effect.Remove(w, 1), "detached game");
        f.game.game_attached = true;
        check(effect.Apply(w, 64) && effect.Remove(w, -1) && deltas.empty() &&
              !(w.*get)(-1) && !(w.*get)(64), "invalid slots");
        check(effect.Apply(w, 1) && words[write] == -2 && (w.*get)(1) == words[read],
              "write and query native modifier slots");
        check(effect.Remove(w, 1) && words[write] == 0, "effect removal");
        words[read] = 17;
        check((w.*get)(1) == 17, "live getter");
        words[write] = std::numeric_limits<Int>::max();
        (w.*change)(1, 1);
        (w.*change)(1, 0);
        check(words[write] == std::numeric_limits<Int>::min() &&
              deltas == Ids{-2, 2, 1, 0} && f.scores.GetPlayerCurrentScore(1) == 0,
              "wrapping modifier and zero report independent of points");
        f.scores.report = {};
    };
    verify(AdjustPlayerEraScorePerTechBoost{}, 0, 0,
           &GameEras::ChangePlayerEraScorePerTechBoost,
           &GameEras::GetPlayerEraScorePerTechBoost);
    verify(AdjustPlayerEraScorePerCivicBoost{}, 1, 1,
           &GameEras::ChangePlayerEraScorePerCivicBoost,
           &GameEras::GetPlayerEraScorePerCivicBoost);
    verify(AdjustPlayerEraScorePerCurrentTech{}, 2, 2,
           &GameEras::ChangePlayerEraScorePerCurrentTech,
           &GameEras::GetPlayerEraScorePerCurrentTech);
    verify(AdjustPlayerEraScorePerCurrentCivic{}, 3, 3,
           &GameEras::ChangePlayerEraScorePerCurrentCivic,
           &GameEras::GetPlayerEraScorePerCurrentCivic);
    verify(AdjustPlayerEraScorePerCityReligionConversion{}, 4, 4,
           &GameEras::ChangePlayerEraScorePerCityReligionConversion,
           &GameEras::GetPlayerEraScorePerCityReligionConversion);
    verify(AdjustPlayerEraScorePerDistrictConstructed{}, 5, 5,
           &GameEras::ChangePlayerEraScorePerDistrictConstructed,
           &GameEras::GetPlayerEraScorePerDistrictConstructed);
    verify(AdjustPlayerEraScorePerCorpsKilled{}, 7, 7,
           &GameEras::ChangePlayerEraScorePerCorpsKilled,
           &GameEras::GetPlayerEraScorePerCorpsKilled);
    verify(AdjustPlayerEraScorePerArmyKilled{}, 8, 8,
           &GameEras::ChangePlayerEraScorePerArmyKilled,
           &GameEras::GetPlayerEraScorePerArmyKilled);
    verify(AdjustPlayerEraScorePerTradeRouteCompleted{}, 9, 9,
           &GameEras::ChangePlayerEraScorePerTradeRouteCompleted,
           &GameEras::GetPlayerEraScorePerTradeRouteCompleted);
    verify(AdjustPlayerEraScorePerContinentDiscovered{}, 10, 10,
           &GameEras::ChangePlayerEraScorePerContinentDiscovered,
           &GameEras::GetPlayerEraScorePerContinentDiscovered);
    verify(AdjustPlayerEraScorePerNaturalWonderDiscovered{}, 11, 11,
           &GameEras::ChangePlayerEraScorePerNaturalWonderDiscovered,
           &GameEras::GetPlayerEraScorePerNaturalWonderDiscovered);
    verify(AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled{}, 12, 12,
           &GameEras::ChangePlayerEraScorePerNonBarbarianUnitSeaKilled,
           &GameEras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled);
    verify(AdjustPlayerEraScorePerScienceBuildingConstructed{}, 13, 14,
           &GameEras::ChangePlayerEraScorePerScienceBuildingConstructed,
           &GameEras::GetPlayerEraScorePerScienceBuildingConstructed);
    verify(AdjustPlayerEraScorePerCultureBuildingConstructed{}, 14, 13,
           &GameEras::ChangePlayerEraScorePerCultureBuildingConstructed,
           &GameEras::GetPlayerEraScorePerCultureBuildingConstructed);
    verify(AdjustPlayerEraScorePerAerodromeBuildingConstructed{}, 15, 15,
           &GameEras::ChangePlayerEraScorePerAerodromeBuildingConstructed,
           &GameEras::GetPlayerEraScorePerAerodromeBuildingConstructed);
    verify(AdjustPlayerEraScorePerIndustrialBuildingConstructed{}, 16, 16,
           &GameEras::ChangePlayerEraScorePerIndustrialBuildingConstructed,
           &GameEras::GetPlayerEraScorePerIndustrialBuildingConstructed);
    verify(AdjustPlayerEraScorePerArtifactExtracted{}, 18, 18,
           &GameEras::ChangePlayerEraScorePerArtifactExtracted,
           &GameEras::GetPlayerEraScorePerArtifactExtracted);
    verify(AdjustPlayerEraScorePerGreatPersonEarned{}, 19, 19,
           &GameEras::ChangePlayerEraScorePerGreatPersonEarned,
           &GameEras::GetPlayerEraScorePerGreatPersonEarned);
    verify(AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR{}, 20, 20,
           &GameEras::ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR,
           &GameEras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR);
    verify(AdjustPlayerEraScorePerUnitPromotionEarned{}, 21, 21,
           &GameEras::ChangePlayerEraScorePerUnitPromotionEarned,
           &GameEras::GetPlayerEraScorePerUnitPromotionEarned);
}

void TestScoreSignals() {
    EraSignals signals;
    Fixture f;
    auto& w = f.world;
    f.scores.current[0].points[4] = 12;
    w.Initialize(signals);
    check(w.listeners.handles.size() == 26 && w.GetCurrentEra() == 1 &&
          w.GetCurrentEraStartTurn() == 4 && f.scores.GetPlayerCurrentScore(0) == 0,
          "initialize resets the scores, subscribes and applies the starting era");
    f.game.game_attached = false;
    w.UnsubscribeFromSignals();
    check(!signals.tech_boost.Empty() && !signals.promotion.Empty(), "no teardown without a parent");
    f.game.game_attached = true;
    w.UnsubscribeFromSignals();
    w.UnsubscribeFromSignals();
    check(w.listeners.handles.empty() && signals.tech_boost.Empty() && signals.promotion.Empty() &&
          signals.spy.back().Empty() && f.game.GetSignals().team_victorious.Empty() &&
          f.game.GetSignals().great_person_created.Empty(), "detach all era listeners once");
    w.SubscribeToSignals(signals);
    auto& words = f.scores.current[0].modifiers;
    auto& points = f.scores.current[0].points;
    Ids deltas;
    f.scores.report = [&](Int, Int delta) { deltas.push_back(delta); };
    signals.tech_boost.Emit(-1);
    signals.tech_boost.Emit(0);
    signals.civic.Emit(64);
    check(deltas.empty(), "missing players and zero modifiers do not report");
    for (Int i = 0; i < 22; ++i) words[i] = i + 1;
    signals.tech_boost.Emit(0);
    signals.civic_boost.Emit(0);
    signals.technology.Emit(0);
    signals.civic.Emit(0);
    check(points[1] == 1 && points[2] == 2 && points[18] == 3 && points[19] == 4 &&
          deltas == Ids{1, 2, 3, 4}, "rebinding replaces all research subscriptions");

    test::ConstructionFixture city;
    city.religions.religions.Edit().push_back({2, 0, {1, 1}});
    auto& faith = city.city.faith;
    faith.entries = {{.type = 2}};
    signals.religion_changed.Emit(city.religions, faith, 3);
    signals.religion_changed.Emit(city.religions, faith, 2);
    faith.entries[0].initiated = true;
    signals.religion_changed.Emit(city.religions, faith, 2);
    check(points[3] == 5, "only an uninitiated city scores for the religion founder");

    ScoreDistrict district{0};
    signals.district.Emit(nullptr, true);
    signals.district.Emit(&district, false);
    for (auto flag : {&ScoreDistrict::pillaged, &ScoreDistrict::center, &ScoreDistrict::internal,
                      &ScoreDistrict::specialty}) {
        district.*flag = !(district.*flag);
        signals.district.Emit(&district, true);
        district.*flag = !(district.*flag);
    }
    signals.district.Emit(&district, true);
    check(points[4] == 6, "only completed specialty districts qualify");

    ScoreCombatant defeated{1, true, false, 1, 0};
    ScoreCombatant attacker{0, false, false, 0, 2, true};
    signals.combat.Emit({&attacker, &defeated});
    check(points[5] == 8 && points[10] == 13 && points[20] == 21, "naval corps and attacker type");
    defeated.barbarian = true;
    signals.combat.Emit({&attacker, &defeated});
    check(points[5] == 8 && points[10] == 13 && points[20] == 21, "barbarian exclusion");
    defeated = {1, true, false, 2, 2, true};
    signals.combat.Emit({&defeated, nullptr, -1, 0});
    check(points[6] == 9 && points[20] == 42, "defending district gets attacker's type bonus");
    signals.combat.Emit({nullptr, &defeated, 0, -1});
    check(points[6] == 18 && points[20] == 42, "attacking district lacks an attacker unit");
    f.scores.current[1].modifiers[8] = 1;
    attacker.dead = true;
    attacker.formation = 2;
    signals.combat.Emit({&attacker, &defeated});
    check(points[6] == 27 && f.scores.current[1].points[6] == 1, "both sides evaluated on mutual death");

    signals.trade_ended.Emit(0, false);
    signals.trade_ended.Emit(0, true);
    signals.continent.Emit(0);
    signals.wonder.Emit(0);
    check(points[8] == 10 && points[9] == 23, "completed trade and shared discovery category");

    const std::optional<Int> yields[] = {3, std::nullopt, 1, 3};
    ScoreBuilding building{true, yields, 3, 1, 1, 4, 5};
    signals.building.Emit(0, building);
    check(points[11] == 0 && points[14] == 0, "wonder excluded");
    building.wonder = false;
    signals.building.Emit(0, building);
    check(points[11] == 28 && points[12] == 15 && points[13] == 16 && points[14] == 17 &&
          w.GetPlayerEraScorePerScienceBuildingConstructed(0) == 15 &&
          w.GetPlayerEraScorePerCultureBuildingConstructed(0) == 14,
          "listener uses writer slots and counts each science row");
    signals.building.Emit(0, {.civic_chronology = 5});
    signals.building.Emit(0, {.tech_chronology = 4});
    check(points[14] == 34, "maximum prerequisite chronology includes civic alone");

    for (auto& mission : signals.spy) mission.Emit(0, &city.city.city, false);
    signals.artifact.Emit(0);
    signals.great_person.Emit(0);
    signals.promotion.Emit(0, 2, true);
    signals.promotion.Emit(0, 4, false);
    signals.promotion.Emit(0, 3, true);
    check(points[15] == 180 && points[16] == 19 && points[17] == 20 && points[21] == 22,
          "mission, artifact, great person and combat promotion channels");

    w.golden[0] = w.dark[1] = true;
    w.choices[0].active = {1};
    w.OnTeamVictorious();
    check(w.golden[0] && w.dark[1], "early victory leaves age state alone");
    w.SetCurrentEra(2, 17);
    f.reports.clear();
    f.game.GetSignals().team_victorious.Emit(1, 2);
    check(!w.golden[0] && !w.dark[1] && w.choices[0].active.empty() &&
          f.reports == Reports{{0x2c333ac8, 1, {}}, {0x2c333ac8, 0, {}}},
          "last era clears age and dedication state in living-major order");

    f.game.game_attached = false;
    w.configuration_present = false;
    w.Initialize(signals);
    w.ChangePlayerEraScorePerTechBoost(0, 2);
    signals.tech_boost.Emit(0);
    check(w.listeners.handles.empty() && w.GetCurrentEra() == -1 &&
          !f.scores.GetPlayerCurrentScore(0), "detached initialization removes old subscriptions");
}

void TestSpyMission() {
    Fixture f;
    auto& w = f.world;
    AdjustPlayerEraScorePerSpySuccessfulMission effect;
    City city{1, 0};
    Ids deltas, modifiers, quests;
    f.scores.report = [&](Int player, Int delta) {
        check(player == 1, "report player");
        deltas.push_back(delta);
        modifiers.push_back(w.GetPlayerEraScorePerSpySuccessfulMission(1));
    };
    f.scores.is_human = [](Int player) { return player == 1; };
    f.scores.quest_recorded = [&](Int, Int type) { quests.push_back(type); };
    w.ChangePlayerEraScorePerSpySuccessfulMission(-1, 9);
    w.ChangePlayerEraScorePerSpySuccessfulMission(64, 9);
    w.OnSpySuccessfulMission(64, &city, false);
    check(!w.GetPlayerEraScorePerSpySuccessfulMission(-1) &&
          !w.GetPlayerEraScorePerSpySuccessfulMission(64) && deltas.empty(), "invalid slots");
    check(effect.Initialize(-257) && effect.amount == -2 && effect.Initialize() && !effect.amount &&
          effect.Apply(w, 1) && effect.Initialize(511) && effect.amount == 1, "Q8 Amount and zero report");
    f.game.game_attached = false;
    check(!effect.Apply(w, 1) && !effect.Remove(w, 1) && deltas == Ids{0}, "no game");
    f.game.game_attached = true;
    check(effect.Apply(w, 64) && effect.Remove(w, -1) && effect.Apply(w, 1), "effect player bounds");
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, 2);
    check(f.scores.current[1].modifiers[17] == 3 && f.scores.GetPlayerCurrentScore(1) == 0 &&
          deltas == Ids{0, 1, 2} && modifiers == Ids{0, 1, 3}, "modifier changed before report");
    w.OnSpySuccessfulMission(1, nullptr, true);
    w.OnSpySuccessfulMission(0, &city, false);
    w.OnSpySuccessfulMission(1, &city, true);
    check(effect.Remove(w, 1), "remove effect");
    w.OnSpySuccessfulMission(1, &city, false);
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, -3);
    w.OnSpySuccessfulMission(1, &city, false);
    check(deltas == Ids{0, 1, 2, 3, -1, 2, -3, -1} && quests == Ids{15, 15} &&
          f.scores.current[1].points[15] == 4 && f.scores.GetPlayerCurrentScore(1) == 4 &&
          !f.scores.GetPlayerPreviousScore(1), "detected and undetected signals and signed adjustments");
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, std::numeric_limits<Int>::min());
    check(w.GetPlayerEraScorePerSpySuccessfulMission(1) == std::numeric_limits<Int>::max(),
          "modifier wraps on addition");
    w.Reset();
    check(!w.GetPlayerEraScorePerSpySuccessfulMission(1), "new game clears modifier");
}

void TestLifecycle() {
    Fixture f;
    auto& player = f.game.players[1];
    auto& eras = f.player;
    player.id = 1;
    player.game_era = 4;
    eras.Initialize(player);
    check(eras.id == 1 && eras.archive_id == UINT32_MAX && eras.GetEra() == 1,
          "nonparticipant keeps parent and current era");
    player.ever_alive = true;
    eras.Initialize(player);
    check(eras.archive_id == 0x140001 && eras.GetGameEra() == 4, "participant archive identity");
    eras.Uninitialize();
    check(eras.archive_id == UINT32_MAX && eras.GetEra() == -1 && eras.GetGameEra() == 4,
          "uninitialize clears current era only");
    auto& scratch = f.game.scratch_player;
    scratch.id = f.game.scratch_id;
    scratch.era = 7;
    eras.Initialize(scratch);
    check(eras.archive_id == UINT32_MAX && eras.GetEra() == 7, "scratch slot");
    eras.Uninitialize();
    check(scratch.era == -1, "scratch teardown");
}

void TestPlayer() {
    Fixture f;
    auto& w = f.world;
    auto& p = f.player;
    PlayerEras absent{w, -1};
    check(w.GetFirstEra() == 1 && absent.CalculateEra() == 1 && p.CalculateEra() == 1,
          "first era by chronology");
    check(!absent.HasGoldenAge() && !absent.HasDarkAge(), "unattached owner");
    f.tech.definitions = {{1, -1}, {1, 3}, {1, 0}, {1, 2}};
    f.tech.nodes = {{3, false}, {1}, {0}, {2}};
    f.civics.definitions = {{1, 0}, {1, 2}, {1, -1}};
    f.civics.nodes = {{2}, {1}, {0}};
    research::PlayerTechs tech(f.tech);
    civics::PlayerCulture culture(f.civics);
    w.players[0].techs = &tech;
    w.players[0].culture = &culture;
    tech.acquired = {true, true, true, true};
    culture.acquired = {true, false, true};
    check(p.CalculateEra() == 3, "first owned technology wins both ties and disabled items do not count");
    culture.acquired[1] = true;
    check(p.CalculateEra() == 2, "later civic wins");
    f.game.players[0].city_order = {4, 5};
    w.SetCurrentEra(1, 7);
    p.DoTurnActivate();
    using enum init::Step;
    check(p.GetEra() == 2 && p.GetGameEra() == 0 &&
          f.steps == decltype(f.steps){{player_era_signal, 0, 2}, {game_era_signal, 0, 1},
              {city_era_report, 0, 4}, {city_era_report, 0, 5}, {player_era_report, 0, 2}},
          "existing SetEra notifications before world snapshot");
    w.SetCurrentEra(2, 110);
    p.DoTurnActivate();
    check(f.steps.size() == 5 && p.GetGameEra() == 2, "world snapshot on unchanged personal era");
    p.Reset();
    check(p.GetEra() == -1 && p.GetGameEra() == 2 && f.steps.size() == 5, "personal reset only");
    w.SetDarkAge(0, true);
    w.SetGoldenAge(0, true);
    check(p.HasDarkAge() && p.HasGoldenAge(), "delegated ages");
    f.game.game_attached = false;
    check(!p.HasDarkAge() && !p.HasGoldenAge(), "no game");
    f.people.eras.clear();
    check(w.GetFirstEra() == -1 && p.CalculateEra() == -1, "missing definitions");
    check(f.gameplay.calls == 0 && f.map.calls == 0, "personal activation RNG");
}

void TestThresholds() {
    constexpr auto limit = std::numeric_limits<Int>::max();
    check(ClampToInt(-2147483648LL) == -limit && ClampToInt(2147483648LL) == limit &&
          ClampToInt(123) == 123, "symmetric clamp");
    check(ScaleByPercentageClamped(-7, 50) == -3 && ScaleByPercentageClamped(limit, 300) == limit,
          "scale with wide intermediate");
    Rules r;
    r.speed.cost_percent = 67;
    r.speed.scaling = {{99, 150}, {0x50b150fa, 75, {{28, 22}, {28, 23}, {4, 0}}}};
    check(r.speed.GameSpeedScalingMultiplier(28, 0x50b150fa) == 22 &&
          r.speed.GameSpeedScalingMultiplier(14, 0x50b150fa) == 10 &&
          r.speed.GameSpeedScalingMultiplier(14, 7) == 0, "speed override, default and miss");
    check(r.speed.AdjustForGameSpeed(4, 0x50b150fa) == 2 &&
          r.speed.AdjustForGameSpeed(4, 99) == 6, "zero override falls through");
    PlayerThresholds row{r};
    check(row.GetGoldenAgeThreshold() == 22 && row.GetDarkAgeThreshold() == 10 &&
          row.GetBaseline() == 0 && row.shifts == Ids(11), "threshold construction");
    row.shifts[2] = -4;
    row.shifts[7] = -15;
    row.SetBaseline(4, r);
    check(row.GetBaseline() == 4 && row.GetGoldenAgeThreshold() == 7 &&
          row.GetDarkAgeThreshold() == 0, "baseline keeps shifts, clamp after summing");
    r.speed.cost_percent.reset();
    check(r.speed.AdjustForGameSpeed(28, 0x50b150fa) == 28, "no speed");
    row.Reset(r);
    check(row.GetBaseline() == 0 && row.shifts == Ids(11) && row.GetGoldenAgeThreshold() == 28,
          "threshold reset");
    r.speed = {67, {{0x50b150fa, 90}}};
    row.Reset(r);
    check(row.GetGoldenAgeThreshold() == 25 && row.GetDarkAgeThreshold() == 12,
          "Quick uses slight scaling for age thresholds");
    row.SetBaseline(limit, r);
    check(row.GetGoldenAgeThreshold() == 0 && row.GetDarkAgeThreshold() == 0, "32-bit wrap");
}

void TestShifts() {
    Fixture f;
    auto& w = f.world;
    w.rules.speed.cost_percent = 50;
    w.rules.per_city = 2;
    w.rules.per_missing_amenity = 3;
    w.rules.era_tech = -1;
    w.rules.era_civic = -2;
    w.rules.old_tech = -3;
    w.rules.old_civic = -4;
    f.scores.ChangeEraScore(0, 42, 1);
    w.countdown = 2;
    w.thresholds_calculated = w.player_eras_changed = true;
    w.Reset();
    check(w.countdown == -1 && !w.thresholds_calculated && !w.player_eras_changed &&
          w.older_scores.size() == 64 && w.choices.size() == 64 &&
          f.scores.GetPlayerCurrentScore(0) == 0 && f.scores.GetMinScoreForExtraEraScore(63) == 1 &&
          w.GetCurrentEra() == -1 && w.GetCurrentEraStartTurn() == -1, "fresh world reset");
    f.tech.definitions = {{5, 1}, {5, 0}, {5, 2}, {5, 0}, {5, -1}};
    f.tech.nodes = {{0}, {1}, {2}, {3}, {4}};
    f.civics.definitions = {{5, 1}, {5, 0}, {5, 2}, {5, 3}, {5, -1}};
    f.civics.nodes = {{0}, {1}, {2}, {3}, {4}};
    research::PlayerTechs tech(f.tech);
    civics::PlayerCulture culture(f.civics);
    tech.acquired[3] = true;
    w.players[0].techs = &tech;
    w.players[0].culture = &culture;
    City first{5, 0}, second{2, 0};
    identity::CulturalIdentity a{first, 0, {3, 4}}, b{second, 0, {2, 1}};
    GrowthSources low{}, high{};
    low.amenities.civics = 1;
    high.amenities.civics = 6;
    w.players[0].cities.emplace(9, CityView{a, low});
    w.players[0].cities.emplace(5, CityView{b, high});
    f.game.players[0].city_order = {5, 9};
    check(GameEras::GetThresholdShiftFromGovernment(9) == 0, "government stub");
    auto& row = w.thresholds[0];
    row.shifts[7] = 5;
    row.shifts[8] = -5;
    row.shifts[9] = 1;
    w.durations[0].threshold_shift = 9;
    w.RecalculateThresholdShifts(0, 0);
    check(row.shifts == Ids{2, 6, 0, -1, -2, -3, -8, 5, -5, 1, 9} &&
          f.reports == Reports{{0x788b7534, 0, {}}}, "shift columns including tied old civic");
    check(w.GetPlayerGoldenAgeThreshold(0) == 18 && w.GetPlayerDarkAgeThreshold(0) == 11 &&
          w.GetPlayerPreviousGoldenAgeThreshold(0) == 14 && w.GetPlayerPreviousDarkAgeThreshold(0) == 7,
          "speed-scaled and shifted thresholds");
    check(w.GetPlayerGoldenAgeThreshold(-1) == 28 && w.GetPlayerDarkAgeThreshold(64) == 14 &&
          w.GetPlayerPreviousGoldenAgeThreshold(64) == 28 && w.GetPlayerPreviousDarkAgeThreshold(-1) == 14,
          "invalid players use unscaled parameters");
    culture.acquired[3] = true;
    w.RecalculateThresholdShifts(0, 0);
    check(row.shifts[6] == -4 && row.shifts[1] == 6, "recalculation from live sources");
    row.shifts.pop_back();
    w.RecalculateThresholdShifts(0, 1);
    w.RecalculateThresholdShifts(-1, 1);
    check(f.reports.size() == 2 && row.shifts[6] == -4, "invalid row untouched");
}

void TestTiming() {
    Fixture f;
    auto& w = f.world;
    check(w.GetCurrentEraMinimumEndTurn() == 0 && w.GetCurrentEraNumPlayersMoreAdvanced() == 0,
          "uninitialized era");
    f.config.turn_limit = 0x026a0850;
    f.game.max_turns = 99;
    check(w.GetCurrentEraMaximumEndTurn() == 103, "fallback game end");
    w.SetCurrentEra(1, 9);
    w.SetCurrentEra(1, 10);
    check(w.GetCurrentEra() == 1 && w.GetCurrentEraStartTurn() == 4 &&
          f.reports == Reports{{0xf50673b7, -1, 1}} && f.tech.current_era == 1 &&
          f.civics.current_era == 1 && f.people.current_era == 1, "configured start, one signal");
    check(w.GetCurrentEraMinimumEndTurn() == 44 && w.GetCurrentEraMaximumEndTurn() == 64,
          "standard bounds");
    check(!w.IsReadyForTransition(53) && w.IsReadyForTransition(54), "mandatory countdown");
    f.game.players[1].era = 3;
    check(w.GetCurrentEraNumPlayersMoreAdvanced() == 1 && w.GetCurrentEraNumPlayersAsOrLessAdvanced() == 1 &&
          !w.IsReadyForTransition(33) && w.IsReadyForTransition(34), "half advanced, earliest countdown");
    f.people.economic = Economic{67};
    w.SetCurrentEra(0, 44);
    check(w.GetCurrentEraMinimumEndTurn() == 70 && w.GetCurrentEraMaximumEndTurn() == 84 &&
          w.GetCurrentEraNumPlayersMoreAdvanced() == 0, "speed truncation and chronology tie");
    f.game.game_attached = false;
    check(!w.IsReadyForTransition(500) && w.GetCurrentEraMaximumEndTurn() == std::numeric_limits<Int>::max(),
          "no parent");
    w.SetCurrentEra(2, 80);
    check(w.GetCurrentEra() == 2 && w.start_turn == 44 && f.reports.size() == 2, "detached era write");
}

void TestChoices() {
    Fixture f;
    auto& w = f.world;
    PlayerChoices row;
    check(row.available.empty() && row.active.empty() && row.compliments.empty() && row.remaining == 0,
          "choice construction");
    row.available = {1};
    row.active = {2};
    row.compliments = {3};
    row.remaining = 2;
    row.Reset();
    check(row.available.empty() && row.active.empty() && row.compliments.empty() && row.remaining == 0,
          "choice reset");
    w.commemorations.resize(3);
    auto& choices = w.choices[0];
    choices.available = {0, 1};
    choices.compliments = {8, 9};
    choices.remaining = 2;
    Ids out{10}, signals;
    w.GetPlayerCommemorateChoices(0, out);
    check(out == Ids{0, 1} && w.GetPlayerNumAllowedCommemorations(0) == 2, "available and remaining");
    w.GetPlayerCommemorateChoices(-1, out);
    check(out.empty() && w.GetPlayerNumAllowedCommemorations(64) == 0, "invalid owner");
    w.effects.commemorated = [&](Int id, Int owner) {
        check(w.HasActiveCommemoration(owner, id) && choices.remaining == 1 - Int(signals.size()),
              "commit before signal");
        signals.push_back(id);
    };
    w.Commemorate(64, 0);
    w.Commemorate(0, -1);
    check(choices.remaining == 2 && signals.empty(), "bad dedication rejected");
    w.Commemorate(0, 2);
    w.Commemorate(0, 2);
    w.Commemorate(0, 0);
    w.GetPlayerActiveCommemorations(0, out);
    check(out == Ids{2, 2} && signals == out && !w.HasActiveCommemoration(0, -1) &&
          !w.HasActiveCommemoration(-1, 2) && !w.HasActiveCommemoration(0, 0) &&
          f.reports.size() == 2, "low-level commit checks definition and count only");
    w.GetPlayerActiveCommemorations(64, out);
    check(out.empty(), "invalid active list");
    choices.active.insert(choices.active.begin() + 1, -1);
    w.effects.uncommemorated = [&](Int id, Int owner) {
        check(owner == 0 && choices.active[0] == -1 && choices.active.size() == 3,
              "clear each item before dispatch");
        signals.push_back(-id);
    };
    f.game.game_attached = false;
    w.UncommemorateAll(0);
    check(choices.active.size() == 3, "no game leaves choices intact");
    f.game.game_attached = true;
    w.UncommemorateAll(0);
    check(choices.active.empty() && signals == Ids{2, 2, -2, -2}, "clear after dispatch, skip holes");
    w.GetPlayerComplimentChoices(0, out);
    check(out == Ids{8, 9}, "compliment list");
    w.GetPlayerComplimentChoices(-1, out);
    check(out.empty(), "invalid compliment list");
    w.moments.emplace(9, Moment{32, 1});
    w.effects.complimented = [&](Int id, Int type, Int player, Int actor) {
        check(choices.compliments.empty(), "compliment clears before signal");
        out = {id, type, player, actor};
    };
    w.ComplimentPrideMoment(0, 10);
    check(choices.compliments.size() == 2, "missing compliment ignored");
    w.ComplimentPrideMoment(0, 9);
    check(out == Ids{9, 32, 0, 1}, "accepted compliment");
    choices.compliments = {11};
    w.ComplimentPrideMoment(0, 11);
    check(choices.compliments.empty() && out[0] == 9, "missing history consumes offer");
    w.ChangePlayerAlwaysAllowedCommemorationQuestCount(0, 2);
    check(w.IsPlayerAlwaysAllowedCommemorationQuest(0), "allow quest");
    w.ChangePlayerAlwaysAllowedCommemorationQuestCount(0, -3);
    w.ChangePlayerAlwaysAllowedCommemorationQuestCount(-1, 2);
    check(!w.IsPlayerAlwaysAllowedCommemorationQuest(0) && !w.IsPlayerAlwaysAllowedCommemorationQuest(-1)
          && w.always_allowed[0] == -1, "quest reference count");
}

void TestAges() {
    Fixture f;
    auto& w = f.world;
    Ids signals;
    w.effects.dark_changed = [&](Int id, bool on) {
        check(w.HasDarkAge(id) == on, "dark flag before signal");
        signals.push_back((on ? 1 : -1) * (id + 1));
    };
    w.effects.golden_changed = [&](Int id, bool on) {
        check(w.HasGoldenAge(id) == on, "golden flag before signal");
        signals.push_back((on ? 10 : -10) * (id + 1));
    };
    w.SetGoldenAge(1, true);
    w.SetGoldenAge(1, true);
    w.SetGoldenAge(-1, true);
    w.SetDarkAge(0, true);
    w.SetDarkAge(0, true);
    w.SetDarkAge(64, true);
    check(signals == Ids{20, 1} && !w.HasGoldenAge(64) && !w.HasDarkAge(-1), "change-only signals");
    w.DoGoldenAgesAndDarkAges(1, -1);
    check(signals.size() == 2 && f.reports.empty(), "missing next era");
    w.choices[0].available = {1, 2, 3, 4};
    w.thresholds[0].shifts[9] = 1;
    f.scores.ChangeEraScore(0, 33, 0);
    f.scores.ChangeEraScore(1, 13, 2);
    identity::Player owner{.id = 0};
    w.players[0].loyalty = &owner;
    w.DoGoldenAgesAndDarkAges(1, 0);
    check(signals == Ids{20, 1, -20, 2, -1, 10}, "per-player clear and reassign order");
    check(w.HasHeroicGoldenAge(0) && w.GetPlayerNumAllowedCommemorations(0) == 3 &&
          w.players[0].excess_score == 4 && owner.excess_score == 4 && w.HasDarkAge(1),
          "heroic recovery and dark age");
    w.choices[0].active = {1, 2};
    w.choices[0].remaining = 0;
    check(w.HasHeroicGoldenAge(0) && !w.HasHeroicGoldenAge(1) && !w.HasHeroicGoldenAge(-1),
          "active choices preserve heroic status");
    check(w.thresholds[0].GetBaseline() == 33 && w.thresholds[0].shifts[9] == 0 &&
          w.GetPlayerGoldenAgeThreshold(0) == 66 && w.GetPlayerDarkAgeThreshold(1) == 22,
          "carry baseline and history");
    check(f.reports == Reports{{0xa7e78c7a, 1, {}}, {0x2c333ac8, 1, {}}, {0x788b7534, 1, {}},
          {0x2c333ac8, 1, {}}, {0x2c333ac8, 0, {}}, {0x788b7534, 0, {}}, {0x2c333ac8, 0, {}}},
          "age report order");
    f.scores.ChangeEraScore(1, 9, 2);
    f.scores.ChangeEraScore(0, 33, 0);
    w.DoGoldenAgesAndDarkAges(0, 2);
    check(!w.HasDarkAge(1) && !w.HasGoldenAge(1) && w.HasGoldenAge(0) &&
          w.players[0].excess_score == 0 && w.thresholds[0].shifts[7] == 10 &&
          w.thresholds[1].shifts[8] == -5, "inclusive normal and golden boundaries");
}

struct Transfers : ActivationEffects {
    Ids events;
    void TransferCityByCulturalIdentity(Id city, Int target) override {
        check(target == 62, "first free city owner");
        events.push_back(static_cast<Int>(city));
    }
    void Run(ActivationStep) override {}
    void Send(movement::Event) override {}
    void CalculateScore(bool) override {}
    void ActivateAIControl(bool) override {}
    std::span<const Id> CityOrder() const override { return {}; }
    ActivationCity* FindCity(Id) override { return nullptr; }
    void ActivateCity(Id) override {}
    std::span<const Id> UnitOrder() const override { return {}; }
    void TurnStartCheck(Id) override {}
    void CheckPromoteNotification(Id) override {}
    bool& ProcessedTurn(Id) override { throw std::logic_error("unexpected unit call"); }
    void ReportAttacksRemaining(Id, Int) override {}
    void ReportProcessedTurn(Id) override {}
    std::span<const Id> FormationOrder() const override { return {}; }
};

void TestCityLoss() {
    Fixture f;
    auto& w = f.world;
    Transfers transfers;
    w.players[0].transfers = &transfers;
    f.game.players[0].difficulty = 0;
    w.difficulties = {{50, 1}};
    w.HandleDarkAgeCityLoss(0);
    check(transfers.events.empty(), "no free city owner");
    f.game.lists.free = {62, 63};
    Map map{60, 26, true, false};
    City capital{1, 0}, weak{2, 0}, strong{8, 0}, middle{4, 0};
    identity::CulturalIdentity a{capital, 0, {1, 10}}, b{weak, 0, {14, 10}},
                               c{strong, 0, {27, 10}}, d{middle, 0, {40, 10}};
    a.capital = true;
    identity::Player owner{.id = 0};
    const identity::CulturalIdentity* cities[]{&a, &b, &c, &d};
    identity::Context pressure{.map = &map, .alive = {&owner, 1}, .cities = cities};
    w.pressure = &pressure;
    f.game.players[0].city_order = {3, 1, 4, 2};
    GrowthSources growth;
    for (Int i = 0; i < 4; ++i) w.players[0].cities.emplace(i + 1, CityView{*cities[i], growth});
    w.effects.city_lost = [&](Int player, Int city) {
        check(player == 0, "losing owner");
        transfers.events.push_back(-city);
    };
    check(w.LessPressure(0, 2, 3) && !w.LessPressure(0, 3, 4) && !w.LessPressure(0, 9, 2),
          "raw pressure differentiates cities even with capped loyalty");
    Ids ties;
    for (Int i = 10; i < 39; ++i) {
        ties.push_back(i);
        w.players[0].cities.emplace(i, CityView{b, growth});
    }
    w.SortByPressure(0, std::span{ties}.first(28));
    check(ties.front() == 10 && ties[27] == 37, "28 tied cities preserve order");
    w.SortByPressure(0, ties);
    for (Int i = 0; i < 29; ++i) check(ties[i] == 38 - i, "29 tied cities partition");
    w.HandleDarkAgeCityLoss(0);
    check(transfers.events == Ids{-2, 2, -4, 4}, "exclude capital, round half up and signal before transfer");
    transfers.events.clear();
    f.processor.players[0].human = false;
    w.HandleDarkAgeCityLoss(0);
    check(transfers.events == Ids{-2, 2}, "minimum one for positive AI percentage");
    f.processor.players[0].alive = false;
    w.HandleDarkAgeCityLoss(0);
    check(transfers.events.size() == 2, "dead player");
}

void TestTransition() {
    Fixture f;
    auto& w = f.world;
    w.enabled = false;
    w.DoTurn(4);
    check(!w.thresholds_calculated && w.GetCurrentEra() == -1, "capability guard");
    w.enabled = true;
    w.DoTurn(4);
    check(w.GetCurrentEra() == 1 && w.thresholds_calculated && w.countdown == -1 &&
          w.GetPlayerDarkAgeThreshold(0) == 11 && w.GetPlayerGoldenAgeThreshold(1) == 25 &&
          f.reports == Reports{{0x788b7534, 1, {}}, {0x788b7534, 0, {}}, {0xf50673b7, -1, 1}},
          "opening thresholds before era assignment");
    f.game.players[1].era = 0;
    f.reports.clear();
    w.DoTurn(34);
    check(w.countdown == 9 && f.reports == Reports{{0xa47d34e3, 1, 10}, {0xa47d34e3, 0, 10}},
          "countdown broadcast before first decrement");
    f.game.players[1].era = 1;
    for (Int turn = 35; turn <= 43; ++turn) w.DoTurn(turn);
    check(w.countdown == 0 && w.GetCurrentEra() == 1 && f.gameplay.calls == 0, "zero waits one turn");
    f.config.random_agendas = {{0, 1, {1}, 0}, {2, 1, {1}, 0}};
    f.scores.previous[0].points[0] = 10;
    f.scores.ChangeEraScore(0, 25, 0);
    w.SetDarkAge(0, true);
    w.commemorations = {{}, {0, 0}, {1, 0}, {2, -1}, {-1, 1}, {3, -1}, {-1, 3}};
    w.choices[1].active = {4};
    Ids order;
    w.effects.uncommemorated = [&](Int choice, Int who) {
        check(choice == 4 && who == 1 && f.scores.GetPlayerPreviousScore(0) == 25,
              "snapshots before cleanup");
        order.push_back(1);
    };
    w.effects.notify = [&](Int id, Hash type) {
        check(id == 0 && w.GetPlayerNumAllowedCommemorations(id) == 1 && w.HasDarkAge(id),
              "human notified before heroic change");
        order.push_back(type == 0x403ba153 ? 2 : type == 0x23ec7eff ? 3 : -1);
    };
    w.effects.era_changed = [&](Int before, Int after) {
        check(before == 1 && after == 0 && f.agendas == Ids{0} && w.GetCurrentEra() == 0 &&
              w.start_turn == 44 && w.HasHeroicGoldenAge(0), "era signal after ages and agendas");
        order.push_back(4);
    };
    w.DoTurn(44);
    check(order == Ids{1, 2, 3, 4} && w.countdown == -1 && w.choices[0].available == Ids{0, 1, 2, 6} &&
          w.GetPlayerNumAllowedCommemorations(0) == 3 && w.GetPlayerNumAllowedCommemorations(1) == 1,
          "chronological range filtering with tied boundaries");
    f.scores.ChangeEraScore(0, 5, 2);
    check(f.scores.GetPlayerCurrentScore(0) == 30 && f.scores.GetPlayerPreviousScore(0) == 25 &&
          w.older_scores[0].GetTotalScore() == 10 && w.GetPlayerPreviousGoldenAgeThreshold(0) == 25 &&
          w.GetPlayerGoldenAgeThreshold(0) == 58 && f.gameplay.calls == 1 && f.map.calls == 0,
          "deep snapshots, cumulative scores, only external agenda consumes RNG");
    w.effects = {};
    w.ages_enabled = false;
    w.countdown = 0;
    w.DoTurn(84);
    check(w.GetCurrentEra() == 2 && w.HasGoldenAge(0) && w.choices[0].remaining == 1 &&
          f.agendas == Ids{0} && w.older_scores[0].GetTotalScore() == 25,
          "age capability gates ages and agendas only");
    w.DoTurn(999);
    check(w.countdown == -1 && w.GetCurrentEra() == 2, "last era");
    w.Reset();
    w.configuration_present = false;
    w.DoTurn(1);
    check(w.GetCurrentEra() == 1 && w.GetCurrentEraStartTurn() == -1, "configuration fallback");
}

} // namespace

int main() {
    try {
        TestConstruction();
        TestEmergencyGold();
        TestScoreModifiers();
        TestScoreSignals();
        TestSpyMission();
        TestLifecycle();
        TestPlayer();
        TestThresholds();
        TestShifts();
        TestTiming();
        TestChoices();
        TestAges();
        TestCityLoss();
        TestTransition();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::Eras
// XP2 test 0x299e4d0
void test_0x299e4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299e4d0";
}
// XP2 test 0x299e700
void test_0x299e700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299e700";
}
// XP2 test 0x2994970
void test_0x2994970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2994970";
}
// XP2 test 0x29962c0
void test_0x29962c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29962c0";
}
// XP2 test 0x2996140
void test_0x2996140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2996140";
}
// XP2 test 0x2997910
void test_0x2997910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2997910";
}
// XP2 test 0x299a620
void test_0x299a620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299a620";
}
// XP2 test 0x299ab90
void test_0x299ab90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299ab90";
}
// XP2 test 0x2998b70
void test_0x2998b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2998b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerChoices
// XP2 test 0x299def0
void test_0x299def0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299def0";
}
// XP2 test 0x299df30
void test_0x299df30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299df30";
}
// XP2 test 0x299f730
void test_0x299f730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299f730";
}
// XP2 test 0x29945c0
void test_0x29945c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29945c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerThresholds
// XP2 test 0x299e250
void test_0x299e250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x299e250";
}
// XP2 test 0x29a0430
void test_0x29a0430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a0430";
}
// XP2 test 0x29a0550
void test_0x29a0550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a0550";
}
// XP2 test 0x29a0850
void test_0x29a0850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a0850";
}
// XP2 test 0x29a09a0
void test_0x29a09a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a09a0";
}
// XP2 test 0x2994840
void test_0x2994840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2994840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Eras
// XP2 test 0x2aee600
void test_0x2aee600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2aee600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed
// XP2 test 0x2435ff0
void test_0x2435ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435ff0";
}
// XP2 test 0x2587030
void test_0x2587030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2587030";
}
// XP2 test 0x23a5e20
void test_0x23a5e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5e20";
}
// XP2 test 0x23a5e30
void test_0x23a5e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled
// XP2 test 0x2436010
void test_0x2436010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436010";
}
// XP2 test 0x2587590
void test_0x2587590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2587590";
}
// XP2 test 0x23a5f50
void test_0x23a5f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5f50";
}
// XP2 test 0x23a5f60
void test_0x23a5f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted
// XP2 test 0x2436030
void test_0x2436030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436030";
}
// XP2 test 0x2587af0
void test_0x2587af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2587af0";
}
// XP2 test 0x23a6080
void test_0x23a6080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6080";
}
// XP2 test 0x23a6090
void test_0x23a6090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion
// XP2 test 0x2436050
void test_0x2436050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436050";
}
// XP2 test 0x2588050
void test_0x2588050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2588050";
}
// XP2 test 0x23a61b0
void test_0x23a61b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a61b0";
}
// XP2 test 0x23a61c0
void test_0x23a61c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a61c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost
// XP2 test 0x2436070
void test_0x2436070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436070";
}
// XP2 test 0x25885b0
void test_0x25885b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25885b0";
}
// XP2 test 0x23a62e0
void test_0x23a62e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a62e0";
}
// XP2 test 0x23a62f0
void test_0x23a62f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a62f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered
// XP2 test 0x2436090
void test_0x2436090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436090";
}
// XP2 test 0x2588b10
void test_0x2588b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2588b10";
}
// XP2 test 0x23a6410
void test_0x23a6410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6410";
}
// XP2 test 0x23a6420
void test_0x23a6420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled
// XP2 test 0x24360b0
void test_0x24360b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24360b0";
}
// XP2 test 0x2589070
void test_0x2589070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2589070";
}
// XP2 test 0x23a6540
void test_0x23a6540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6540";
}
// XP2 test 0x23a6550
void test_0x23a6550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed
// XP2 test 0x24360d0
void test_0x24360d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24360d0";
}
// XP2 test 0x25895d0
void test_0x25895d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25895d0";
}
// XP2 test 0x23a6670
void test_0x23a6670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6670";
}
// XP2 test 0x23a6680
void test_0x23a6680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic
// XP2 test 0x24360f0
void test_0x24360f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24360f0";
}
// XP2 test 0x2589b30
void test_0x2589b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2589b30";
}
// XP2 test 0x23a67a0
void test_0x23a67a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a67a0";
}
// XP2 test 0x23a67b0
void test_0x23a67b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a67b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech
// XP2 test 0x2436110
void test_0x2436110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436110";
}
// XP2 test 0x258a090
void test_0x258a090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258a090";
}
// XP2 test 0x23a68d0
void test_0x23a68d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a68d0";
}
// XP2 test 0x23a68e0
void test_0x23a68e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a68e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed
// XP2 test 0x2436130
void test_0x2436130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436130";
}
// XP2 test 0x258a5f0
void test_0x258a5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258a5f0";
}
// XP2 test 0x23a6a00
void test_0x23a6a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6a00";
}
// XP2 test 0x23a6a10
void test_0x23a6a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned
// XP2 test 0x2436150
void test_0x2436150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436150";
}
// XP2 test 0x258ab50
void test_0x258ab50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258ab50";
}
// XP2 test 0x23a6b30
void test_0x23a6b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6b30";
}
// XP2 test 0x23a6b40
void test_0x23a6b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed
// XP2 test 0x2436170
void test_0x2436170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436170";
}
// XP2 test 0x258b0b0
void test_0x258b0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258b0b0";
}
// XP2 test 0x23a6c60
void test_0x23a6c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6c60";
}
// XP2 test 0x23a6c70
void test_0x23a6c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered
// XP2 test 0x2436190
void test_0x2436190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436190";
}
// XP2 test 0x258b610
void test_0x258b610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258b610";
}
// XP2 test 0x23a6d90
void test_0x23a6d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6d90";
}
// XP2 test 0x23a6da0
void test_0x23a6da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR
// XP2 test 0x2437de0
void test_0x2437de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437de0";
}
// XP2 test 0x25feab0
void test_0x25feab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25feab0";
}
// XP2 test 0x23d35e0
void test_0x23d35e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d35e0";
}
// XP2 test 0x23d35f0
void test_0x23d35f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d35f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled
// XP2 test 0x24361b0
void test_0x24361b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24361b0";
}
// XP2 test 0x258bb70
void test_0x258bb70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258bb70";
}
// XP2 test 0x23a6ec0
void test_0x23a6ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6ec0";
}
// XP2 test 0x23a6ed0
void test_0x23a6ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed
// XP2 test 0x24361d0
void test_0x24361d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24361d0";
}
// XP2 test 0x258c0d0
void test_0x258c0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258c0d0";
}
// XP2 test 0x23a6ff0
void test_0x23a6ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a6ff0";
}
// XP2 test 0x23a7000
void test_0x23a7000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission
// XP2 test 0x24361f0
void test_0x24361f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24361f0";
}
// XP2 test 0x258c630
void test_0x258c630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258c630";
}
// XP2 test 0x23a7120
void test_0x23a7120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7120";
}
// XP2 test 0x23a7130
void test_0x23a7130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerTechBoost
// XP2 test 0x2436210
void test_0x2436210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436210";
}
// XP2 test 0x258cb90
void test_0x258cb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258cb90";
}
// XP2 test 0x23a7250
void test_0x23a7250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7250";
}
// XP2 test 0x23a7260
void test_0x23a7260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted
// XP2 test 0x2436230
void test_0x2436230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436230";
}
// XP2 test 0x258d0f0
void test_0x258d0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258d0f0";
}
// XP2 test 0x23a7380
void test_0x23a7380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7380";
}
// XP2 test 0x23a7390
void test_0x23a7390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a7390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned
// XP2 test 0x2436250
void test_0x2436250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436250";
}
// XP2 test 0x258d650
void test_0x258d650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x258d650";
}
// XP2 test 0x23a74b0
void test_0x23a74b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a74b0";
}
// XP2 test 0x23a74c0
void test_0x23a74c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a74c0";
}
#endif // XP2 scaffold
