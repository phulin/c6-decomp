#include "GameCore/Cache/GameEras/EventStream/Entry.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/AutoRegister.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>

namespace {

using namespace Simulation;
using namespace Simulation::Eras;
namespace init = Simulation::Initialization;
using Ids = std::vector<Int>;
using Reports = std::vector<std::tuple<Hash, Int, std::optional<Int>>>;
constexpr Hash ancient = 0x3000, classical = 0x4000, medieval = 0x5000;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture : init::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map;
    init::Initializer game{config, processor, gameplay, map, *this};
    GameCore::Game::GreatPeople people;
    GameCore::Game::Techs tech;
    GameCore::Game::Culture civics;
    Score::Eras scores;
    GameCore::Game::Eras world{game, people, tech, civics, scores};
    GameCore::Player::Eras player{world, 0};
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

void TestEraCache() {
    using Cache = GameCore::Cache::Game::Eras;
    using Player = GameCore::PlayerTypes;
    using Choice = GameCore::CommemorationTypes;
    constexpr auto last = Player(63);
    Fixture f;
    auto& world = f.world;
    world.SetCurrentEra(1, 70);
    world.countdown = 6;
    f.game.players[0].era = 0;
    world.golden[63] = world.dark[0] = true;
    world.always_allowed[0] = -2;
    world.always_allowed[63] = 2;
    auto& choices = world.choices[63];
    choices.available = {8, 1, 8};
    choices.compliments = {21, 5};
    choices.active = {4};
    choices.remaining = 1;
    auto& current = f.scores.current[63];
    auto& previous = f.scores.previous[63];
    current.points = {9, -3, 1};
    previous.points = {std::numeric_limits<int>::max(), 1};
    world.older_scores[63].points = {-5, 2};
    for (int i = 0; i < 22; ++i) {
        current.modifiers[i] = 100 + i;
        previous.modifiers[i] = -100 - i;
        world.older_scores[63].modifiers[i] = 300 + i;
    }
    auto& thresholds = world.thresholds[63];
    thresholds.baseline = 17;
    thresholds.golden = 53;
    thresholds.dark = 32;
    thresholds.shifts = {4, -6};
    auto& prior = world.previous_thresholds[63];
    prior.golden = 31;
    prior.dark = 8;
    prior.shifts = {-10};

    Cache cache;
    cache.Initialize(&world, true);
    check(cache.GetCurrentEra() == GameCore::EraTypes(1) && cache.GetFinalEra() == GameCore::EraTypes(2) &&
          cache.GetCurrentEraStartTurn() == 4 && cache.GetCurrentEraMinimumEndTurn() == 44 &&
          cache.GetCurrentEraMaximumEndTurn() == 64 && cache.GetNextEraCountdown() == 6 &&
          cache.GetCurrentEraNumPlayersMoreAdvanced() == 1 && cache.GetCurrentEraNumPlayersAsOrLessAdvanced() == 1,
          "cached era chronology and advancement");
    check(cache.HasGoldenAge(last) && cache.HasHeroicGoldenAge(last) && !cache.HasDarkAge(last) &&
          cache.HasDarkAge(Player(0)) && !cache.IsPlayerAlwaysAllowedCommemorationQuest(Player(0)) &&
          cache.IsPlayerAlwaysAllowedCommemorationQuest(last), "age flags and positive quest counters");
    check(cache.GetPlayerCurrentScore(last) == 7 && cache.GetPlayerPreviousScore(last) == std::numeric_limits<int>::min(),
          "cached score totals wrap at 32 bits");
    check(cache.GetPlayerGoldenAgeThreshold(last) == 51 && cache.GetPlayerDarkAgeThreshold(last) == 30 &&
          cache.GetPlayerGoldenAgeBaseThreshold(last) == 53 && cache.GetPlayerDarkAgeBaseThreshold(last) == 32 &&
          cache.GetPlayerThresholdBaseline(last) == 17 && cache.GetPlayerPreviousGoldenAgeThreshold(last) == 21 &&
          cache.GetPlayerPreviousDarkAgeThreshold(last) == 0, "cached shifted, base and previous thresholds");

    using Getter = int (Cache::*)(Player) const;
    struct Modifier { Getter current, previous; int slot; };
    constexpr Modifier modifiers[] = {
        {&Cache::GetPlayerCurrentEraScorePerTechBoost,
         &Cache::GetPlayerPreviousEraScorePerTechBoost, 0},
        {&Cache::GetPlayerCurrentEraScorePerCivicBoost,
         &Cache::GetPlayerPreviousEraScorePerCivicBoost, 1},
        {&Cache::GetPlayerCurrentEraScorePerCurrentTech,
         &Cache::GetPlayerPreviousEraScorePerCurrentTech, 2},
        {&Cache::GetPlayerCurrentEraScorePerCurrentCivic,
         &Cache::GetPlayerPreviousEraScorePerCurrentCivic, 3},
        {&Cache::GetPlayerCurrentEraScorePerCityReligionConversion,
         &Cache::GetPlayerPreviousEraScorePerCityReligionConversion, 4},
        {&Cache::GetPlayerCurrentEraScorePerDistrictConstructed,
         &Cache::GetPlayerPreviousEraScorePerDistrictConstructed, 5},
        {&Cache::GetPlayerCurrentEraScorePerCorpsKilled,
         &Cache::GetPlayerPreviousEraScorePerCorpsKilled, 7},
        {&Cache::GetPlayerCurrentEraScorePerArmyKilled,
         &Cache::GetPlayerPreviousEraScorePerArmyKilled, 8},
        {&Cache::GetPlayerCurrentEraScorePerTradeRouteCompleted,
         &Cache::GetPlayerPreviousEraScorePerTradeRouteCompleted, 9},
        {&Cache::GetPlayerCurrentEraScorePerContinentDiscovered,
         &Cache::GetPlayerPreviousEraScorePerContinentDiscovered, 10},
        {&Cache::GetPlayerCurrentEraScorePerNaturalWonderDiscovered,
         &Cache::GetPlayerPreviousEraScorePerNaturalWonderDiscovered, 11},
        {&Cache::GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled,
         &Cache::GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled, 12},
        {&Cache::GetPlayerCurrentEraScorePerScienceBuildingConstructed,
         &Cache::GetPlayerPreviousEraScorePerScienceBuildingConstructed, 13},
        {&Cache::GetPlayerCurrentEraScorePerCultureBuildingConstructed,
         &Cache::GetPlayerPreviousEraScorePerCultureBuildingConstructed, 14},
        {&Cache::GetPlayerCurrentEraScorePerAerodromeBuildingConstructed,
         &Cache::GetPlayerPreviousEraScorePerAerodromeBuildingConstructed, 15},
        {&Cache::GetPlayerCurrentEraScorePerIndustrialBuildingConstructed,
         &Cache::GetPlayerPreviousEraScorePerIndustrialBuildingConstructed, 16},
        {&Cache::GetPlayerCurrentEraScorePerSpySuccessfulMission,
         &Cache::GetPlayerPreviousEraScorePerSpySuccessfulMission, 17},
        {&Cache::GetPlayerCurrentEraScorePerArtifactExtracted,
         &Cache::GetPlayerPreviousEraScorePerArtifactExtracted, 18},
        {&Cache::GetPlayerCurrentEraScorePerGreatPersonEarned,
         &Cache::GetPlayerPreviousEraScorePerGreatPersonEarned, 19},
        {&Cache::GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR,
         &Cache::GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR, 20},
        {&Cache::GetPlayerCurrentEraScorePerUnitPromotionEarned,
         &Cache::GetPlayerPreviousEraScorePerUnitPromotionEarned, 21},
    };
    for (const auto& [now, before, slot] : modifiers) {
        check((cache.*now)(last) == (slot == 15 ? 113 : 100 + slot) && (cache.*before)(last) == -100 - slot,
              "reflected modifier slots and current aerodrome alias");
        check((cache.*now)(Player(-1)) == 0 && (cache.*before)(Player(64)) == 0, "invalid modifier player");
    }
    eastl::vector<int> values{99};
    cache.GetPlayerCurrentEraScores(last, values);
    check(values == eastl::vector<int>{9, -3, 1}, "current points");
    cache.GetPlayerPreviousEraScores(last, values);
    check(values == eastl::vector<int>{std::numeric_limits<int>::max(), 1}, "previous points");
    cache.GetPlayerPreviousPreviousEraScores(last, values);
    check(values == eastl::vector<int>{-5, 2}, "older points");
    cache.GetPlayerThresholdShifts(last, values);
    check(values == eastl::vector<int>{4, -6}, "threshold shift order");
    cache.GetPlayerComplimentChoices(last, values);
    check(values == eastl::vector<int>{21, 5}, "compliment ids");
    eastl::vector<Choice> ids;
    cache.GetPlayerCommemorateChoices(last, ids);
    check(ids == eastl::vector<Choice>{Choice(8), Choice(1), Choice(8)}, "ordered dedication ids");
    cache.GetPlayerActiveCommemorations(last, ids);
    check(ids == eastl::vector<Choice>{Choice(4)} && cache.GetPlayerNumAllowedCommemorations(last) == 1,
          "active and remaining dedications");
    for (Player invalid : {Player(-1), Player(64)}) {
        check(!cache.HasGoldenAge(invalid) && !cache.HasHeroicGoldenAge(invalid) && !cache.HasDarkAge(invalid) &&
              !cache.IsPlayerAlwaysAllowedCommemorationQuest(invalid) && !cache.GetPlayerCurrentScore(invalid) &&
              !cache.GetPlayerPreviousScore(invalid) && !cache.GetPlayerNumAllowedCommemorations(invalid) &&
              cache.GetPlayerGoldenAgeThreshold(invalid) == 10 && cache.GetPlayerGoldenAgeBaseThreshold(invalid) == 10 &&
              cache.GetPlayerPreviousGoldenAgeThreshold(invalid) == 10 && !cache.GetPlayerThresholdBaseline(invalid) &&
              !cache.GetPlayerDarkAgeThreshold(invalid) && !cache.GetPlayerDarkAgeBaseThreshold(invalid) &&
              !cache.GetPlayerPreviousDarkAgeThreshold(invalid), "invalid player defaults");
        for (auto read : {&Cache::GetPlayerCurrentEraScores, &Cache::GetPlayerPreviousEraScores,
                          &Cache::GetPlayerPreviousPreviousEraScores, &Cache::GetPlayerThresholdShifts,
                          &Cache::GetPlayerComplimentChoices}) {
            values = {42};
            (cache.*read)(invalid, values);
            check(values.empty(), "invalid player clears output");
        }
        for (auto read : {&Cache::GetPlayerCommemorateChoices, &Cache::GetPlayerActiveCommemorations}) {
            ids = {Choice(5)};
            (cache.*read)(invalid, ids);
            check(ids.empty(), "invalid player clears dedications");
        }
    }

    GameCore::Cache::GameEras::EventStream::Entry event;
    Cache::Fill(&world, event.m_kValues, true);
    Cache::Values saved;
    saved = event.m_kValues;
    auto& v = event.m_kValues.m_kVariants;
    const auto& original = saved.m_kVariants;
    check(saved == event.m_kValues && v.m_akPreviousPreviousPlayerScores[63].iEraScorePerAerodromeBuildingConstructed == 315,
          "event copy preserves older modifiers");
    v.m_akPreviousPreviousPlayerScores[63].vEraScores[1]++;
    check(v.m_akPreviousPreviousPlayerScores[63] != original.m_akPreviousPreviousPlayerScores[63] &&
          !(saved == event.m_kValues), "independent score history");
    v = original;
    v.m_akCurrentPlayerChoices[63].vActiveCommemorations.clear();
    check(v.m_akCurrentPlayerChoices[63] != original.m_akCurrentPlayerChoices[63] && !(v == original),
          "independent choices");
    v = original;
    v.m_akPreviousPlayerThresholds[63].vThresholdShifts[0]++;
    check(v.m_akPreviousPlayerThresholds[63] != original.m_akPreviousPlayerThresholds[63] && !(v == original),
          "independent threshold histories");
    v = original;
    Cache::Fill(nullptr, event.m_kValues, false);
    current.points = {2};
    world.golden.clear();
    world.dark.clear();
    world.always_allowed.clear();
    world.choices.clear();
    Cache::Check(&world, event.m_kValues);
    cache.Update(nullptr, true, true);
    cache.Uninitialize();
    check(saved == event.m_kValues && cache.GetPlayerCurrentScore(last) == 7, "scratch, null and teardown preserve values");
    cache.Update(&world, true, true);
    check(cache.GetPlayerCurrentScore(last) == 2 && !cache.HasGoldenAge(last) && !cache.HasHeroicGoldenAge(last) &&
          !cache.HasDarkAge(Player(0)) && cache.IsPlayerAlwaysAllowedCommemorationQuest(last),
          "sync refresh clears short age arrays and preserves absent quest flags");
    cache.Update(event);
    v.m_akCurrentPlayerScores[63].vEraScores.clear();
    check(cache.GetPlayerCurrentScore(last) == 7 && cache.HasHeroicGoldenAge(last), "replay owns its snapshot");
}

void TestConstruction() {
    Fixture f;
    f.people.current_era = f.tech.current_era = f.civics.current_era = 2;
    auto ages = GameCore::Game::Eras::Construct(f.game, f.people, f.tech, f.civics, f.scores);
    check(ages.GetCurrentEra() == -1 && f.tech.current_era == -1 && f.civics.current_era == -1 &&
          ages.start_turn == -1 && ages.countdown == -1 && !ages.player_eras_changed &&
          !ages.thresholds_calculated && ages.golden.empty() && ages.dark.empty() &&
          ages.credits.empty() && ages.always_allowed.empty() && ages.older_scores.empty() &&
          ages.choices.empty() && ages.thresholds.empty() && ages.previous_thresholds.empty() &&
          ages.listeners.handles.empty() && f.scores.current.empty() && f.scores.previous.empty() &&
          f.scores.extra_per_pride_moment.empty() && f.scores.minimum_for_extra.empty(),
          "construction precedes per-player allocation");
    check(ages.EditParent() == &f.game && ages.GetParent() == &f.game, "bound game parent");
    Components::Context context;
    Components::Game registry(context, {});
    check(!GameCore::Game::Eras::Get(registry), "missing era component");
    registry.AddComponent(std::make_unique<Components::Component>(), "Other");
    registry.AddComponent(std::make_unique<Components::ErasComponent>(ages), "GameEras");
    registry.eras_index = 1;
    check(GameCore::Game::Eras::Get(registry) == &ages, "registered game era manager");
    EraSignals signals;
    ages.SubscribeToSignals(signals);
    registry.UninitializeComponents();
    check(signals.tech_boost.Empty() && ages.listeners.handles.empty(), "game teardown releases era signals");

    f.game.players[1].game_era = 3;
    auto player = GameCore::Player::Eras::Construct(ages, 1);
    check(player.id == 1 && player.archive_id == UINT32_MAX && player.GetGameEra() == -1 &&
          player.GetEra() == -1 && f.game.players[0].era == 1, "only the selected player starts without eras");
    check(GameCore::Player::Eras::Construct(ages, -1).id == -1, "absent player parent");
    f.game.scratch_player.era = 8;
    check(GameCore::Player::Eras::Construct(ages, f.game.scratch_id).GetEra() == -1, "scratch player parent");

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
    GameCore::Rules::Economic::Instance rules;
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
    auto players = std::make_unique<Test::ConstructionFixture>();
    auto& player = players->game.players[1];
    player.id = 1;
    players->game.player_to_index[1] = players->game.player_to_id[1] = 1;
    players->processor.players[1].valid = true;
    Modifiers::Events::Objects objects{players->cities, players->yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto subject = std::make_shared<GameEffects::Objects::Player>(objects, &player, 0, 0);
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    auto ref = std::make_shared<Modifiers::DefinitionRef>(definition);
    GameEffects::EffectParameters params{effects, ref, owner};

    Components::Context context;
    Components::Game registry(context, {});
    registry.AddComponent(std::make_unique<Components::Component>(), "Other");
    registry.AddComponent(std::make_unique<Components::ErasComponent>(w), "GameEras");
    registry.eras_index = 1;
    GameCore::Game::Instance game;
    game.components = &registry;
    auto& active = GameCore::Context::Globals::ms_pkCurrentGame;
    auto* previous = std::exchange(active, &game);
    check(&GameCore::Game::Eras::Edit() == &w, "active game's indexed eras component");
    auto& factories = GameEffects::Registry<GameEffects::IModifierEffectFactory>::GetTypes();
    const auto count = factories.size();
    const auto verify = [&]<class Effect>(Effect fresh, Int write, Int read, auto change, auto get) {
        static_assert(sizeof(Effect) == 16 && std::is_base_of_v<GameEffects::Effects::PlayerEffect, Effect>);
        words.fill(0);
        Ids deltas;
        f.scores.report = [&](Int id, Int delta) {
            check(id == 1, "only the valid player reports");
            deltas.push_back(delta);
        };
        check(fresh.Apply(&player) && deltas == Ids{0}, "value initialization clears Amount");
        using Factory = GameEffects::Factories::EffectFactory<Effect>;
        GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, Factory>{};
        auto& factory = *factories.back();
        check(factory.GetTypeId() == GameCore::Utilities::MakeHash(Effect::GetTypeName()) &&
              factory.GetSupportsRemove(), "registered effect type");
        definition->arguments = {{"Amount", "-1.00390625"}};
        auto effect = factory.Create(params);
        check(effect && effect->SupportsRemove() && owner.use_count() == 2 && ref.use_count() == 2,
              "initialized product releases argument context");
        active = nullptr;
        check(!effect->Apply(subject, 1) && !effect->Remove(subject, 1) &&
              !fresh.Apply(nullptr) && !fresh.Remove(nullptr), "no game before player dereference");
        active = &game;
        check(!effect->Apply(owner, 1) && !effect->Remove(owner, 1), "non-player subject rejected");
        player.id = 64;
        check(fresh.Apply(&player) && !(w.*get)(64), "upper player bound");
        player.id = -1;
        check(fresh.Remove(&player) && !(w.*get)(-1) && deltas == Ids{0}, "negative player bound");
        player.id = 1;
        check(effect->Apply(subject, 1) && words[write] == -2 && (w.*get)(1) == words[read],
              "signed Q8 and native modifier slots");
        check(effect->Remove(subject, 1) && words[write] == 0, "effect removal");
        definition->arguments.clear();
        check(effect->Initialize(params) && effect->Apply(subject, 2) && words[write] == 0 &&
              deltas == Ids{0, -2, 2, 0}, "missing Amount resets a reused product");
        words[read] = 17;
        check((w.*get)(1) == 17, "live getter");
        words[write] = std::numeric_limits<Int>::max();
        (w.*change)(1, 1);
        (w.*change)(1, 0);
        check(words[write] == std::numeric_limits<Int>::min() &&
              deltas == Ids{0, -2, 2, 0, 1, 0} && f.scores.GetPlayerCurrentScore(1) == 0,
              "wrapping modifier and zero report independent of points");
        f.scores.report = {};
    };
    verify(GameEffects::Effects::AdjustPlayerEraScorePerTechBoost{}, 0, 0,
           &GameCore::Game::Eras::ChangePlayerEraScorePerTechBoost,
           &GameCore::Game::Eras::GetPlayerEraScorePerTechBoost);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost{}, 1, 1,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCivicBoost,
           &GameCore::Game::Eras::GetPlayerEraScorePerCivicBoost);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech{}, 2, 2,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCurrentTech,
           &GameCore::Game::Eras::GetPlayerEraScorePerCurrentTech);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic{}, 3, 3,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCurrentCivic,
           &GameCore::Game::Eras::GetPlayerEraScorePerCurrentCivic);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion{}, 4, 4,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCityReligionConversion,
           &GameCore::Game::Eras::GetPlayerEraScorePerCityReligionConversion);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed{}, 5, 5,
           &GameCore::Game::Eras::ChangePlayerEraScorePerDistrictConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerDistrictConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled{}, 7, 7,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCorpsKilled,
           &GameCore::Game::Eras::GetPlayerEraScorePerCorpsKilled);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled{}, 8, 8,
           &GameCore::Game::Eras::ChangePlayerEraScorePerArmyKilled,
           &GameCore::Game::Eras::GetPlayerEraScorePerArmyKilled);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted{}, 9, 9,
           &GameCore::Game::Eras::ChangePlayerEraScorePerTradeRouteCompleted,
           &GameCore::Game::Eras::GetPlayerEraScorePerTradeRouteCompleted);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered{}, 10, 10,
           &GameCore::Game::Eras::ChangePlayerEraScorePerContinentDiscovered,
           &GameCore::Game::Eras::GetPlayerEraScorePerContinentDiscovered);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered{}, 11, 11,
           &GameCore::Game::Eras::ChangePlayerEraScorePerNaturalWonderDiscovered,
           &GameCore::Game::Eras::GetPlayerEraScorePerNaturalWonderDiscovered);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled{}, 12, 12,
           &GameCore::Game::Eras::ChangePlayerEraScorePerNonBarbarianUnitSeaKilled,
           &GameCore::Game::Eras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed{}, 13, 14,
           &GameCore::Game::Eras::ChangePlayerEraScorePerScienceBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerScienceBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed{}, 14, 13,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCultureBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerCultureBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed{}, 15, 15,
           &GameCore::Game::Eras::ChangePlayerEraScorePerAerodromeBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerAerodromeBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed{}, 16, 16,
           &GameCore::Game::Eras::ChangePlayerEraScorePerIndustrialBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerIndustrialBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission{}, 17, 17,
           &GameCore::Game::Eras::ChangePlayerEraScorePerSpySuccessfulMission,
           &GameCore::Game::Eras::GetPlayerEraScorePerSpySuccessfulMission);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted{}, 18, 18,
           &GameCore::Game::Eras::ChangePlayerEraScorePerArtifactExtracted,
           &GameCore::Game::Eras::GetPlayerEraScorePerArtifactExtracted);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned{}, 19, 19,
           &GameCore::Game::Eras::ChangePlayerEraScorePerGreatPersonEarned,
           &GameCore::Game::Eras::GetPlayerEraScorePerGreatPersonEarned);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR{}, 20, 20,
           &GameCore::Game::Eras::ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR,
           &GameCore::Game::Eras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned{}, 21, 21,
           &GameCore::Game::Eras::ChangePlayerEraScorePerUnitPromotionEarned,
           &GameCore::Game::Eras::GetPlayerEraScorePerUnitPromotionEarned);
    check(factories.size() == count + 21, "all era score factories registered");
    words.fill(0);
    definition->arguments = {{"Amount", "1.99609375"}};
    using Spy = GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission;
    const auto spy_factory = std::ranges::find_if(factories, [](const auto& factory) {
        return factory->GetTypeId() == GameCore::Utilities::MakeHash(Spy::GetTypeName());
    });
    check(spy_factory != factories.end(), "registered spy dedication");
    auto spy = (*spy_factory)->Create(params);
    City city{1, 0};
    check(spy && spy->Apply(subject, 3) && words[17] == 1, "positive spy dedication");
    w.OnSpySuccessfulMission(1, &city, false);
    check(spy->Remove(subject, 3) && words[17] == 0 && f.scores.GetPlayerCurrentScore(1) == 1,
          "removing the modifier preserves earned score");
    factories.resize(count);
    active = previous;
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

    Test::ConstructionFixture city;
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
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, 0);
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, 1);
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, 2);
    check(f.scores.current[1].modifiers[17] == 3 && f.scores.GetPlayerCurrentScore(1) == 0 &&
          deltas == Ids{0, 1, 2} && modifiers == Ids{0, 1, 3}, "modifier changed before report");
    w.OnSpySuccessfulMission(1, nullptr, true);
    w.OnSpySuccessfulMission(0, &city, false);
    w.OnSpySuccessfulMission(1, &city, true);
    w.ChangePlayerEraScorePerSpySuccessfulMission(1, -1);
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
    GameCore::Player::Eras absent{w, -1};
    check(w.GetFirstEra() == 1 && absent.CalculateEra() == 1 && p.CalculateEra() == 1,
          "first era by chronology");
    check(!absent.HasGoldenAge() && !absent.HasDarkAge(), "unattached owner");
    f.tech.definitions = {{1, -1}, {1, 3}, {1, 0}, {1, 2}};
    f.tech.nodes = {{3, false}, {1}, {0}, {2}};
    f.civics.definitions = {{1, 0}, {1, 2}, {1, -1}};
    f.civics.nodes = {{2}, {1}, {0}};
    GameCore::Player::Techs tech(f.tech);
    GameCore::Player::Culture culture(f.civics);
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
    Eras::Rules r;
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
    GameCore::Player::Techs tech(f.tech);
    GameCore::Player::Culture culture(f.civics);
    tech.acquired[3] = true;
    w.players[0].techs = &tech;
    w.players[0].culture = &culture;
    City first{5, 0}, second{2, 0};
    GameCore::City::CulturalIdentity a{first, 0, {3, 4}}, b{second, 0, {2, 1}};
    GrowthSources low{}, high{};
    low.amenities.civics = 1;
    high.amenities.civics = 6;
    w.players[0].cities.emplace(9, CityView{a, low});
    w.players[0].cities.emplace(5, CityView{b, high});
    f.game.players[0].city_order = {5, 9};
    check(GameCore::Game::Eras::GetThresholdShiftFromGovernment(9) == 0, "government stub");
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
    GameCore::Player::CulturalIdentity owner{.id = 0};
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
    void Send(Simulation::Movement::Event) override {}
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
    GameCore::Map::IInstance map{60, 26, true, false};
    City capital{1, 0}, weak{2, 0}, strong{8, 0}, middle{4, 0};
    GameCore::City::CulturalIdentity a{capital, 0, {1, 10}}, b{weak, 0, {14, 10}},
                               c{strong, 0, {27, 10}}, d{middle, 0, {40, 10}};
    a.capital = true;
    GameCore::Player::CulturalIdentity owner{.id = 0};
    const GameCore::City::CulturalIdentity* cities[]{&a, &b, &c, &d};
    Identity::Context pressure{.map = &map, .alive = {&owner, 1}, .cities = cities};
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
        TestEraCache();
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

// XP2 test 0x2994970 Eras::CreateComponent
// XP2 test 0x2996140 Eras::InitializeLogging
// XP2 test 0x29962c0 Eras::Uninitialize
// XP2 test 0x2997910 Eras::LogTopGlobalMoments
// XP2 test 0x2998b70 Eras::SendQuestRecordedNotification
// XP2 test 0x299a620 Eras::LogGoldenAgesAndDarkAges
// XP2 test 0x299ab90 Eras::LogPrideMoment
// XP2 test 0x299e4d0 Eras::~Eras
// XP2 test 0x299e700 Eras::~Eras
// XP2 test 0x29945c0 PlayerChoices::toString
// XP2 test 0x299def0 PlayerChoices::operator=
// XP2 test 0x299df30 PlayerChoices::~PlayerChoices
// XP2 test 0x299f730 PlayerChoices::operator=
// XP2 test 0x2994290 PlayerScores::GetLogString
// XP2 test 0x29943c0 PlayerScores::toString
// XP2 test 0x299e170 PlayerScores::~PlayerScores
// XP2 test 0x2994840 PlayerThresholds::toString
// XP2 test 0x299e250 PlayerThresholds::~PlayerThresholds
// XP2 test 0x29a0430 PlayerThresholds::operator=
// XP2 test 0x29a0550 PlayerThresholds::PlayerThresholds
// XP2 test 0x29a0850 PlayerThresholds::PlayerThresholds
// XP2 test 0x29a09a0 PlayerThresholds::operator=

// XP2 test 0x2aee600 Eras::~Eras
