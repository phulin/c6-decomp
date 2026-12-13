#include "c6/eras.hpp"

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
        TestSpyMission();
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
