#include "BehaviorTreeGame.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Research.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/WorldBuilder/Map/Serializer.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "GameCore/Scripting/ScriptHost.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "Simulation/UnitAiTurns.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "MapComponentFixture.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/MapFiles.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/PlayerStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PropertyStream.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <sstream>
#include <tuple>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
}

namespace GameCore::AI::Operation {
extern Data::TypedVariantManager ms_kVariantManager;
}

namespace {

using namespace Simulation;
using namespace Simulation::Initialization;
using GameCore::Utilities::MakeHash;
using enum Step;
constexpr Hash ancient = 0x10000, classical = 0x20000, medieval = 0x30000;
using Ids = std::vector<Id>;
using GameCore::UnitPromotionClassTypes;

void expect(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Call {
    Step step;
    Id first = -1, second = -1;
    bool operator==(const Call&) const = default;
};
using Calls = std::vector<Call>;

struct Fixture : Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turn;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{10, 6, true, false};
    Initializer game{config, turn, gameplay, map_random, *this, &map};
    Calls calls;
    std::vector<Error> errors;
    std::vector<std::tuple<Id, Id, Id>> agendas;
    bool ai = false, generated = true, assigned = true;
    Id local = -1;
    std::uint32_t components = 0;
    Script script = Script::lua;
    std::function<void(Step)> observe;
    std::function<void()> assign;

    Fixture() {
        config.sync_seed = 591941;
        config.EditMapConfiguration().SetSeedInput(917431);
        config.start_era = ancient;
        config.start_eras = {{ancient, -4000}, {classical, -1000}, {medieval, 400}};
        config.eras = {{ancient, 0}, {classical, 1}, {medieval, 2}};
        config.leaders = {{0x1111, 0}, {0x1112, 1}};
        config.civilizations = {{0x2222, 0}, {0x2223, 1}};
    }

    void slot(Id id, Hash level = major, Id status = 3) {
        config.slots.at(id) = GameCore::Configuration::Player::Instance{status, 0x2222, 0x1111, level};
    }

    void Run(Step step, Id a, Id b) override {
        calls.push_back({step, a, b});
        if (observe) observe(step);
    }
    bool AIActive() const override { return ai; }
    std::uint32_t ComponentCount() const override { return components; }
    Id EngineLocalPlayer() const override { return local; }
    Id HistoricalAgenda(Id player) const override { return player == 4 ? 7 : -1; }
    void SelectRandomAgendas(const RandomAgenda& row, Id player) override {
        expect(player == -1 && row.tags == Ids{4, 8}, "agenda arguments");
        agendas.emplace_back(row.era, row.count, row.visibility);
    }
    Script ResolveScriptPath() override {
        expect(game.IsGenerating() && game.visibility_disabled, "resolution flags");
        return script;
    }
    bool GenerateRandomMap() override {
        expect(game.visibility_disabled && map_random.seed == config.GetMapConfiguration().GetRandomSeed(), "map reset before generation");
        return generated;
    }
    bool AssignStartingPositions() override {
        if (assign) assign();
        return assigned;
    }
    void ReportError(Error error, Hash code) override {
        expect(code == 0x5c1317d7, "generation error code");
        errors.push_back(error);
    }
    bool saw(Step step) const {
        return std::ranges::find(calls, step, &Call::step) != calls.end();
    }
};

void test_start_era_values() {
    Fixture f;
    auto& row = f.config.start_eras[0];
    row.era_type = "ERA_ANCIENT";
    row.ignore_goody_hut_turn = true;
    expect(row.GetTypeHash() == row.type, "GetTypeHash");
    expect(row.GetEraType() == row.era_type, "GetEraType");
    expect(row.GetEraTypeHash() == row.type, "GetEraTypeHash");
    row.faith = -14;
    expect(row.GetFaith() == row.faith, "GetFaith");
    row.gold = -13;
    expect(row.GetGold() == row.gold, "GetGold");
    row.growth_rate = -12;
    expect(row.GetGrowthRate() == row.growth_rate, "GetGrowthRate");
    expect(row.IsIgnoreGoodyHutTurn() == row.ignore_goody_hut_turn, "IsIgnoreGoodyHutTurn");
    expect(row.IsObsoleteReligion() == row.obsolete_religion, "IsObsoleteReligion");
    row.production_rate = -9;
    expect(row.GetProductionRate() == row.production_rate, "GetProductionRate");
    row.starting_amenities_capital = -8;
    expect(row.GetStartingAmenitiesCapital() == row.starting_amenities_capital, "GetStartingAmenitiesCapital");
    row.starting_amenities_other_cities = -7;
    expect(row.GetStartingAmenitiesOtherCities() == row.starting_amenities_other_cities, "GetStartingAmenitiesOtherCities");
    row.starting_housing_capital = -6;
    expect(row.GetStartingHousingCapital() == row.starting_housing_capital, "GetStartingHousingCapital");
    row.starting_housing_other_cities = -5;
    expect(row.GetStartingHousingOtherCities() == row.starting_housing_other_cities, "GetStartingHousingOtherCities");
    row.starting_melee_strength_major = -4;
    expect(row.GetStartingMeleeStrengthMajor() == row.starting_melee_strength_major, "GetStartingMeleeStrengthMajor");
    row.starting_melee_strength_minor = -3;
    expect(row.GetStartingMeleeStrengthMinor() == row.starting_melee_strength_minor, "GetStartingMeleeStrengthMinor");
    row.starting_population_capital = -2;
    expect(row.GetStartingPopulationCapital() == row.starting_population_capital, "GetStartingPopulationCapital");
    row.starting_population_other_cities = -1;
    expect(row.GetStartingPopulationOtherCities() == row.starting_population_other_cities, "GetStartingPopulationOtherCities");
    row.starting_ranged_strength_major = 0;
    expect(row.GetStartingRangedStrengthMajor() == row.starting_ranged_strength_major, "GetStartingRangedStrengthMajor");
    row.starting_ranged_strength_minor = 1;
    expect(row.GetStartingRangedStrengthMinor() == row.starting_ranged_strength_minor, "GetStartingRangedStrengthMinor");
    row.tiles = 2;
    expect(row.GetTiles() == row.tiles, "GetTiles");
    expect(row.GetYear() == row.year, "GetYear");
    GameCore::Player::Instance player;
    player.id = 5;
    f.config.slots[5].status = 3;
    expect(!player.IsAI(f.config), "human slot");
    f.config.slots[5].status = 0;
    expect(player.IsAI(f.config), "any nonhuman slot");
}

void test_configuration_root() {
    Fixture f;
    auto& c = f.config;
    auto& root = c.EditRootValues();
    expect(&GetInstance(f.game) == &c && root.game == &c.GetGameValues() &&
           &root.players == &c.GetPlayers() && &root.map == &c.GetMapConfiguration(),
           "root exposes live game, player and map values");
    for (Id i = 0; i < 64; ++i)
        expect(c.GetPlayers()[i].GetID() == i, "all player keys initialized in order");
    expect(c.fallback.GetID() == -1 && c.GetParticipantsIDs().empty(), "separate fallback");
    c.EditPlayers()[7] = GameCore::Configuration::Player::Instance{3};
    root.players[2].status = 1;
    c.fallback.status = 3;
    c.EditMapConfiguration().SetSeedInput(0xf23456ab);
    c.AllocateMap();
    c.InitializeGameVariants();
    expect(c.GetParticipantsIDs().empty() && &c.EditRootValues() == &root &&
           c.GetMapConfiguration().GetRandomSeed() == 0xf23456ab && c.GetPlayers()[7].GetID() == 7,
           "repeat allocation preserves values and cached list");
    c.Initialize();
    expect(c.GetParticipantsIDs() == Ids{2, 7} && c.fallback.GetSlotStatus() == 3,
           "reinitialization keeps values and rebuilds participants");
    GameCore::Configuration::Game::Instance copy = c;
    copy.EditRootValues().game->sync_seed = 8;
    copy.EditMapConfiguration().SetSeedInput(99);
    copy.EditPlayers()[7].SetAlive(true);
    expect(copy.GetMapConfiguration().GetRandomSeed() == 99 &&
           c.GetMapConfiguration().GetRandomSeed() == 0xf23456ab &&
           copy.GetSyncRandomSeed() == 8 && c.GetSyncRandomSeed() == 591941 &&
           !c.slots[7].alive && copy.GetPlayers()[7].GetID() == 7, "independent copy");
    copy = c;
    expect(copy.GetMapConfiguration().GetRandomSeed() == 0xf23456ab &&
           &copy.GetMapConfiguration().GetValues() != &c.GetMapConfiguration().GetValues() &&
           copy.GetSyncRandomSeed() == 591941 && &copy.GetGameValues() != &c.GetGameValues(),
           "assignment retains local views");

    std::weak_ptr<int> token;
    {
        GameCore::Configuration::Game::Instance owner;
        auto lifetime = std::make_shared<int>(1);
        token = lifetime;
        owner.turn_from_date = [lifetime](Hash, Id, Id, Hash, Hash) { return *lifetime; };
        lifetime.reset();
        expect(!token.expired(), "owned configuration state alive");
    }
    expect(token.expired(), "configuration releases owned state");
}

void test_configuration_load() {
    Fixture f;
    auto& config = EditInstance(f.game);
    expect(&config == &GetInstance(f.game) && &config.EditGameValues() == &config.GetGameValues(),
           "live mutable game configuration");
    config.EditGameValues().max_turns = 91;
    expect(f.config.GetMaxTurns() == 91, "game variant edit reaches active context");
    config.slots[3].status = 3;
    config.fallback.status = 4;
    config.UpdatePlayerLists();
    const auto& live = config.GetParticipants();
    expect(live.size() == 1 && live.front() == &config.slots[3], "participant slot view");
    config.slots[3].status = 2;
    GameCore::Configuration::Game::Instance copy = config;
    expect(live.front()->status == 2 && copy.GetParticipants().at(0) == &copy.slots[3],
           "cached membership points into each copy even after a status edit");
    copy = config;
    expect(copy.GetParticipants().at(0) == &copy.slots[3], "assigned participants rebound");

    using Properties = PlotYield::PropertyMap;
    Properties root;
    auto child = [&](const char* key) -> Properties& {
        auto& value = root[MakeHash(key)];
        value.type = 10;
        value.entries = std::make_shared<Properties>();
        return *value.entries;
    };
    auto& game = child("GAME_ROOT");
    game[MakeHash("GAME_SYNC_RANDOM_SEED")].Set(0xf1234567u);
    game[MakeHash("GAME_START_YEAR")].Set(-300);
    game[MakeHash("GAME_QUICK_MOVEMENT")].Set(true);
    game[MakeHash("GAME_NO_BARBARIANS")].Set(true);
    game[MakeHash("GAME_NO_FREE_CITIES")].Set(true);
    auto& map = child("MAP_ROOT");
    map[MakeHash("RANDOM_SEED")].Set(123u);
    child("PLAYER_0")[MakeHash("SLOT_STATUS")].Set(1);
    child("PLAYER_2")[MakeHash("SLOT_STATUS")].Set(3);
    root[713].Set(17);
    expect(&(config = root) == &config && config.GetParticipantsIDs() == Ids{0, 2} &&
           live.size() == 2 && live[0] == &config.slots[0] && live[1] == &config.slots[2] &&
           config.slots[0].GetTeam() == -1 && config.fallback.GetSlotStatus() == 4,
           "typed root assignment initializes views without allocating teams");
    map[MakeHash("RANDOM_SEED")].Set(456u);
    expect(config.GetMapConfiguration().GetRandomSeed() == 123 && config.GetMaxTurns() == 0 &&
           config.no_barbarians && config.no_free_cities &&
           config.GetStoredStartYear() == -300 && config.IsQuickMovement() && !config.IsHotseat() &&
           config.GetGameSpeedType() == 0 && config.GetCalendarType() == 0 &&
           config.GetSyncRandomSeed() == 0xf1234567 && config.EditRootValues().values.at(713).AsInt() == 17 &&
           config.start_eras.size() == 3, "owned nested configuration and retained definition rows");

    using namespace MessageStream;
    std::stringstream bytes;
    Properties player;
    player[MakeHash("SLOT_STATUS")].Set(3);
    player[MakeHash("TEAM")].Set(0);
    player[MakeHash("CIVILIZATION_LEVEL_TYPE_ID")].Set(major);
    player[MakeHash("LEADER_NAME")].Set("Ada");
    player[MakeHash("IS_ALIVE")].Set(true);
    auto& position = player[MakeHash("STARTING_POSITION")];
    position.type = 2;
    position.SetValue(4, 2, std::string("\x07\0\0\0\xfe\xff\xff\xff", 8), 0x21000000);
    player[948].Set(-8);
    WriteProperties(bytes, player, PropertyKeys::hashes);
    auto& slot = config.slots[5];
    slot.civilization = 99;
    expect(&(bytes >> slot) == &bytes && bytes.peek() == EOF && slot.GetID() == 5 &&
           slot.GetLeaderName() == "Ada" && slot.IsMajor() && slot.IsHuman() && slot.alive &&
           slot.GetStartingPosition() == PlotCoord{7, -2} && !slot.civilization &&
           slot.variants.at(948).AsInt() == -8 && live.size() == 2,
           "player map replaces values without changing its index or rebuilding lists");

    auto header = [&](Hash count) {
        bytes.str("");
        bytes.clear();
        Write(bytes, Id{1});
        WriteProperties(bytes, root, PropertyKeys::empty_names);
        Write(bytes, count);
    };
    header(2);
    WriteProperties(bytes, {}, PropertyKeys::hashes);
    WriteProperties(bytes, player, PropertyKeys::empty_names);
    bytes.put('!');
    expect(&(bytes >> config) == &bytes && bytes.get() == '!' && config.GetParticipantsIDs() == Ids{1, 2} &&
           live.at(0) == &config.slots[1] && live.at(1) == &config.slots[2] &&
           config.slots[0].status == 2 && config.slots[1].GetTeam() == 0 &&
           config.slots[2].GetTeam() == 1 && config.slots[5].status == 2 &&
           config.GetMapConfiguration().GetRandomSeed() == 456, "ordered overrides then missing teams");
    header(0);
    bytes >> config;
    expect(config.GetParticipantsIDs() == Ids{0, 2} && config.slots[0].team == 0 &&
           config.slots[2].team == 1 && bytes.peek() == EOF, "zero count still repairs teams");
    header(65);
    for (int i = 0; i < 63; ++i) WriteProperties(bytes, {}, PropertyKeys::hashes);
    WriteProperties(bytes, player, PropertyKeys::hashes);
    const auto next = bytes.tellp();
    WriteProperties(bytes, player, PropertyKeys::hashes);
    bytes >> config;
    expect(bytes.tellg() == next && config.GetParticipantsIDs() == Ids{63} &&
           live.at(0) == &config.slots[63] && config.fallback.status == 4 &&
           !f.gameplay.calls && !f.map_random.calls, "slot array bounds reads without consuming excess maps");
}

// The host benchmark stores a versioned root followed by User settings.
// Only the root map is common with the XP2 module's configuration stream.
void benchmark_configuration(const char* filename) {
    std::ifstream save(filename, std::ios::binary);
    save.seekg(8914);
    Id version;
    MessageStream::Read(save, version);
    PlotYield::PropertyMap values;
    MessageStream::ReadProperties(save, values);
    expect(version == 1 && save.tellg() == 65937 && values.size() == 67, "benchmark root extent");
    GameCore::Configuration::Game::Instance config;
    config = values;
    values.clear();
    expect(config.GetStoredStartYear() == -4000 && config.GetStartEra() == 2443559767u &&
           config.GetCalendarType() == 854230935 && config.GetGameSpeedType() == 327976177 &&
           config.game_mode == 3915931367u && config.GetSyncRandomSeed() == 2045384735 &&
           config.GetMapConfiguration().GetRandomSeed() == 2045384736, "benchmark game and map");
    expect(config.slots[0].civilization_name == "CIVILIZATION_PHOENICIA" &&
           config.slots[0].leader_name == "LEADER_DIDO" && config.GetParticipants().size() == 43,
           "benchmark active configuration");
    for (Id id = 0; id < 64; ++id) {
        const auto& slot = config.GetPlayers()[id];
        const auto level = id < 17 ? major : id < 41 ? Simulation::Religion::minor_level :
                           id < 62 ? 0u : id == 62 ? free_cities : barbarian;
        const Id team = id < 41 ? id : id < 62 ? -1 : id - 21;
        expect(slot.GetID() == id && slot.GetCivilizationLevelTypeID() == level &&
               slot.GetTeam() == team && slot.GetSlotStatus() == (id == 0 ? 3 : team < 0 ? 2 : 1),
               "benchmark player status, level and team");
    }
    const auto& game = *config.EditRootValues().values.at(MakeHash("GAME_ROOT")).AsMap();
    for (auto name : {"ENABLED_MODS", "REQUIRED_MODS"}) {
        const auto& list = game.at(MakeHash(name));
        expect(list.type == 11 && list.entries && list.entries->size() == 1, "benchmark mod count");
        const auto* mod = list.entries->at(0).AsMap();
        expect(mod && mod->at(MakeHash("MOD_ID")).bytes.c_str() ==
               std::string_view("4873eb62-8ccc-4574-b784-dda455e74e68"), "benchmark mod id");
    }
}

void test_target_binding() {
    using Globals = GameCore::Context::Globals;
    struct RestoreContext {
        decltype(Globals::ms_pkCurrentContext) previous = Globals::ms_pkCurrentContext;
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::AI::Targets supplied;
    GameCore::Player::Instance player;
    expect(!player.EditTargets(), "unbound target manager");
    player.external_targets = &supplied;
    expect(player.EditTargets() == &supplied, "borrow external target manager");
}

void test_configuration_options() {
    GameCore::Configuration::Game::Instance c;
    expect(!c.HasStartYear() && c.GetStoredStartYear() == 0 && c.GetStoredStartTurn() == 0 &&
           c.GetStartYear() == -4000 && !c.IsQuickMovement() && c.GetRealism() == 2,
           "absent options and computed year");
    c.start_year = 0;
    expect(c.HasStartYear() && c.GetStoredStartYear() == 0, "explicit year zero");
    c.start_year = -1000;
    c.resolved_start_turn = 123;
    expect(c.GetStoredStartYear() == -1000 && c.GetStoredStartTurn() == 123 &&
           c.GetStartTurn() == 76, "stored turn differs from live calendar");
    c.turn_limit = 0x809925de;
    c.max_turns = -123;
    c.start_era = 0xff010203;
    c.sync_seed = 0xfedcba98;
    c.realism = 0;
    c.handicap = 0xdededede;
    c.speed = 0xa9876543;
    c.calendar = 5;
    c.quick_movement = true;
    expect(c.GetTurnLimitType() == 0x809925de && c.GetMaxTurns() == -123 &&
           c.GetStartEra() == 0xff010203 && c.GetSyncRandomSeed() == 0xfedcba98 &&
           c.GetRealism() == 0 && c.GetHandicapType() == 0xdededede &&
           c.GetGameSpeedType() == 0xa9876543 && c.GetCalendarType() == 5 &&
           c.IsQuickMovement(), "read raw option values without normalization");
    expect(c.IsSynchronousMultiplayer(), "hotseat is synchronous");
    c.game_mode = 0x10ff95a6;
    expect(c.IsSynchronousMultiplayer(), "cloud is synchronous");
    c.game_mode = 0xe75806e8;
    expect(!c.IsSynchronousMultiplayer(), "network game is not synchronous");
}

void test_slot_values() {
    GameCore::Configuration::Player::Instance detached;
    expect(detached.GetID() == -1, "detached player has no key");
    GameCore::Configuration::Game::Instance parent;
    auto& s = GameCore::Configuration::Player::Instance::Initialize(parent, 42);
    expect(&s == &parent.slots[42] && s.GetSlotStatus() == 2 && !s.IsHumanRequired() &&
           s.GetStartingPosition() == invalid, "uninitialized slot");
    expect(!s.GetCivilizationTypeID() && !s.GetCivilizationLevelTypeID() && !s.GetLeaderTypeID() &&
           !s.GetLeaderRandomPoolID() && !s.GetStartingEraTypeID() && !s.GetAgendaTypeID() &&
           s.GetHandicapTypeID() == none, "missing slot keys have distinct defaults");
    auto& fallback = GameCore::Configuration::Player::Instance::Initialize(parent, 64);
    fallback.SetColor(27);
    expect(&fallback == &parent.fallback && fallback.GetID() == 64 &&
           GameCore::Configuration::Player::Instance::Initialize(parent, -1).GetValues().color == 27 && fallback.GetID() == -1,
           "all out of range keys share fallback values");
    auto& values = s.EditValues();
    values.status = 3;
    values.handicap = 0x97865432;
    s.SetHidden(true);
    s.SetHumanRequired(true);
    s.SetAlive(true);
    s.SetStartingPosition({-4, 88});
    s.SetColor(0xfffeabcd);
    expect(&GameCore::Configuration::Player::Instance::Initialize(parent, 42).GetValues() == &values &&
           &values == &s.GetValues() && s.GetID() == 42 && s.GetSlotStatus() == 3 &&
           s.GetHandicapTypeID() == 0x97865432 && s.IsHumanRequired() && s.IsHidden() &&
           values.alive && values.color == 0xfffeabcd && s.GetStartingPosition() == PlotCoord{-4, 88},
           "slot setters share the live typed values");
    s.SetHidden(false);
    s.SetAlive(false);
    s.SetHumanRequired(false);
    expect(!s.hidden && !s.alive && !s.IsHumanRequired(), "clear independent booleans");
    s.starting_era_name = "";
    expect(s.GetStartingEraTypeID() == none, "empty era");
    s.starting_era_name = "DEFAULT";
    expect(s.GetStartingEraTypeID() == none, "default era");
    s.starting_era_name = "UNDEFINED";
    expect(s.GetStartingEraTypeID() == 0, "undefined era");
    s.starting_era_name = "ERA_ANCIENT";
    expect(s.GetStartingEraTypeID() == MakeHash("ERA_ANCIENT"), "era hash");
}

void test_slot_names() {
    GameCore::Configuration::Game::Instance c;
    GameCore::Configuration::Player::Instance s;
    using namespace std::string_view_literals;
    expect(!s.GetLeaderTypeName(false) && !s.GetCivilizationTypeName(false) &&
           s.GetLeaderTypeName(true) == "UNDEFINED"sv && s.GetCivilizationTypeName(true) == "UNDEFINED"sv,
           "missing type names");
    s.SetLeaderTypeName("RANDOM_POOL1");
    s.SetCivilizationTypeName("RANDOM");
    expect(s.GetLeaderRandomPoolID() == 0xaa26c9a0 && s.GetLeaderTypeName(false) == ""sv &&
           s.GetCivilizationTypeName(false) == ""sv && s.GetLeaderTypeName(true) == "RANDOM"sv &&
           s.GetCivilizationTypeName(true) == "RANDOM"sv, "empty type names");
    s.SetLeaderTypeName("LEADER_A");
    s.SetCivilizationTypeName("CIV_A");
    s.SetCivilizationLevelTypeName("LEVEL_A");
    expect(s.GetLeaderTypeID() == 0x64a1e8e6 && s.GetCivilizationTypeID() == 0x945b5f53 &&
           s.GetLeaderTypeName(true) == "LEADER_A"sv && s.GetCivilizationTypeName(true) == "CIV_A"sv &&
           s.level_name == "LEVEL_A" && s.GetCivilizationLevelTypeID() == MakeHash("LEVEL_A"),
           "resolved names and hashes");
    s.SetCivilizationLevelTypeName(nullptr);
    expect(s.level_name.empty() && s.GetCivilizationLevelTypeID() == none, "clear level");
    expect(s.GetCivilizationDescription().empty() && s.GetCivilizationShortDescription().empty() &&
           s.GetLeaderName().empty() && s.GetNickName().empty(), "absent strings");
    s.SetCivilizationDescription("description");
    s.SetCivilizationShortDescription("short");
    s.SetCivilizationAdjective("adjective");
    expect(s.GetCivilizationDescription() == "description" && s.GetCivilizationAdjective() == "adjective" &&
           s.GetCivilizationShortDescription() == "short" && s.GetLeaderName() == "short",
           "leader name falls back to civilization short description");
    s.SetLeaderName("leader");
    s.nickname = "nick";
    constexpr std::string_view names[]{"LOC_SLOTTYPE_OPEN", "LOC_SLOTTYPE_AI", "LOC_SLOTTYPE_CLOSED",
                                      "nick", "nick", "LOC_SLOTTYPE_AI", "Bad slot type!"};
    for (Id i = 0; i < 7; ++i) {
        s.status = i;
        expect(s.GetSlotName() == names[i] && s.GetPlayerName(c) == (i == 1 || i == 5 ? "leader" : names[i]),
               "slot and player names by status");
    }
    s.status = -1;
    expect(s.GetSlotName() == "Unknown Slot Type!", "out of range");
    s.status = 0;
    s.SetHumanRequired(true);
    expect(s.GetSlotName() == "LOC_SLOTTYPE_HUMANREQ", "required human");
    s.status = 3;
    c.game_mode = 0xe9685ee7;
    expect(s.GetPlayerName(c) == "leader" && s.GetNickName() == "nick", "single player human");
    s.SetCivilizationDescription(nullptr);
    s.SetCivilizationShortDescription(nullptr);
    s.SetCivilizationAdjective(nullptr);
    expect(s.description.empty() && s.short_description.empty() && s.civilization_adjective.empty(),
           "clear description fields");
}

void test_slot_defaults() {
    GameCore::Configuration::Player::Instance s;
    GameCore::Configuration::Game::Instance c;
    s.SetAgendaTypeName("AGENDA_X");
    expect(s.agenda_name == "AGENDA_X" && s.GetAgendaTypeID() == MakeHash("AGENDA_X"), "agenda hash");
    s.SetAgendaTypeName("uNdEfInEd");
    expect(!s.agenda_name && !s.GetAgendaTypeID(), "remove both agenda keys");
    s.SetAgendaTypeName("");
    expect(s.agenda_name == "" && s.GetAgendaTypeID() == none, "empty agenda is present");
    s.SetLeaderTypeName("LEADER_A");
    c.leader_display_names[s.leader] = "default";
    c.historical_agendas["LEADER_A"] = "A";
    expect(s.SetLeaderDefaults(c) && s.GetLeaderName() == "default" && s.agenda_name == "A",
           "definition and first historical agenda");
    s.SetLeaderName("custom");
    c.historical_agendas.clear();
    expect(s.SetLeaderDefaults(c) && s.GetLeaderName() == "custom" && s.agenda == none,
           "preserve custom name, clear missing agenda");
    s.SetLeaderTypeName("LEADER_B");
    c.historical_agendas["LEADER_B"] = "B";
    expect(s.SetLeaderDefaults(c) && s.GetLeaderName() == "custom" && s.agenda_name == "B",
           "query agenda even without definition");
    for (const char* absent : {"RANDOM", "UNDEFINED"}) {
        s.SetLeaderTypeName(absent);
        s.SetLeaderName("old");
        s.SetAgendaTypeName("old");
        expect(s.SetLeaderDefaults(c) && s.display_name.empty() && s.agenda == none,
               "missing leader clears both defaults");
    }
}

void test_calendar() {
    Fixture f;
    auto& c = f.config;
    c.SetStartEra(1);
    expect(c.start_era == classical && c.GetStartYear() == -1000, "index converted to era hash");
    c.SetStartEra(0x9999);
    expect(c.start_era == classical, "unknown setter no-op");
    c.start_era = 0x9999;
    c.ValidateConfiguration();
    expect(c.start_era == ancient, "first definition fallback");
    c.start_era = none;
    c.ValidateConfiguration();
    expect(c.start_era == none && c.GetStartYear() == -4000, "unspecified era");
    c.start_era = 1;
    c.ValidateConfiguration();
    expect(c.start_era == 1 && c.GetStartYear() == -4000, "year compares hash only");
    c.start_eras.clear();
    c.ValidateConfiguration();
    expect(c.start_era == 1, "empty collection rejects sentinel write");
    c.start_year = -1000;
    expect(c.GetStartYear() == -1000 && c.GetStartTurn() == 76, "explicit year and Standard calendar");
    c.calendar = 12;
    c.speed = 21;
    c.turn_from_date = [](Hash calendar, Id year, Id month, Hash speed, Hash era) {
        expect(calendar == 12 && year == -1000 && month == 0 && speed == 21 && era == 1, "calendar call");
        return 91;
    };
    f.game.SetCurrentGameTurn(-9);
    expect(f.game.GetCurrentGameTurn() == -9 && f.game.GetGameStartTurn() == 91, "turn independence");
    f.game.max_turns = 200;
    for (Hash mode : {none, 0x809925deu}) {
        c.turn_limit = mode;
        expect(c.CalculateMaxTurn() == 0 && f.game.GetGameEndTurn() == 0, "no limit");
    }
    c.turn_limit = 0x026a0850;
    c.max_turns = -8;
    expect(c.CalculateMaxTurn() == 500, "nonpositive custom fallback");
    c.max_turns = 200;
    expect(c.CalculateMaxTurn() == 200 && f.game.GetGameEndTurn() == 291, "custom limit");
    c.turn_limit = 0xdef9f0af;
    expect(c.CalculateMaxTurn() == 500 && f.game.GetGameEndTurn() == 201, "fixed calendar limit");
    c.speed_turns = {10, std::nullopt, 22};
    expect(c.CalculateMaxTurn() == 32, "speed increments");
    c.speed_turns = {std::numeric_limits<Id>::max(), 1};
    expect(c.CalculateMaxTurn() == 500, "signed wrapped total");
}

void test_calendar_initialization() {
    Fixture f;
    auto& c = f.config;
    c.start_era = classical;
    c.start_year = -990;
    c.calendar = 0x9e758cfc;
    c.speed = 0x6000;
    c.game_speeds = {{0x5000, {{80, 20}}}, {0x6000, {{3, 20}, {37, 10}}}};
    c.month_count = 10;
    c.turn_limit = 0xdef9f0af;
    f.game.InitializeGameInstance();
    expect(f.turn.turn == 8 && f.game.max_turns == 40 && f.game.GetGameEndTurn() == 41,
           "one speed definition supplies initial date and turn limit");
    c.game_speeds[1].increments[1] = {47, 5};
    expect(c.GetStartTurn() == 12 && c.CalculateMaxTurn() == 50 && f.turn.turn == 8,
           "queries use live increments, processor retains initialized turn");
    c.speed = 0xdead;
    expect(c.GetStartTurn() == 6 && c.CalculateMaxTurn() == 500,
           "invalid speed falls back to index zero only for dates");
    c.speed = 1;
    c.start_year.reset();
    expect(c.GetStartTurn() == 1 && c.CalculateMaxTurn() == 50, "start-era origin and speed index");
    c.calendar = 0x32ea8797;
    expect(c.GetStartTurn() == 5992, "Standard calendar uses fixed origin with later era");
    expect(f.gameplay.calls == 0 && f.map_random.calls == 0, "calendar consumes neither random stream");
}

void test_post_initialize() {
    Fixture f;
    auto& state = f.turn;
    auto& g = f.game;
    auto& a = state.autoplay;
    auto& slot = f.config.slots[1];
    slot.SetAsAI();
    expect(slot.status == 1 && !slot.IsHuman(), "AI status");
    slot.SetAsHuman();
    state.players[1].valid = state.players[1].alive = state.players[1].human = true;
    g.SetLocalPlayer(1);
    g.InitializeAutoplay();
    const auto original = state;
    g.PostInitialize(false);
    expect(state == original && f.calls.empty(), "new game has no pending autoplay change");
    a.SetActive(true);
    g.game_attached = false;
    g.ContextPostInitialize(false, {});
    expect(a.pending_change && !a.active, "detached game");
    g.game_attached = true;
    a.SetObserveAsPlayer(5);
    a.SetReturnAsPlayer(1);
    g.GamePostInitialize(true, {});
    expect(a.active && !slot.IsHuman() && g.local_observer == 5 && g.autoplay_resume_as == 1,
           "post init uses shared slot and observer");
    a.SetActive(false);
    g.PostInitialize(false);
    expect(!a.active && slot.IsHuman() && state.local_player == 1 && g.local_observer == 1,
           "restore local player");
}

void test_phase_setup() {
    Fixture f;
    auto& config = f.config;
    config.network_phase_type = 11;
    config.phase_definitions = std::vector<GameCore::Definition::TurnPhase>{{}, {GameCore::Definition::TurnPhase::dynamic, 7, GameCore::Definition::TurnSegment{7}, 11, 3}};
    for (Hash mode : {0x0c67cee3u, 0xe9685ee7u, 0xffffffffu}) {
        config.game_mode = mode;
        f.game.InitializePhaseProcessor();
        expect(!config.IsNetworkMultiplayer() && config.GetTurnPhaseType() == 0x2a45183d &&
               f.turn.phases == std::vector<GameCore::Definition::TurnPhase>{{}}, "local phases ignore network option");
    }
    for (Hash mode : {0xe75806e8u, 0x0138409au, 0x07cd5e0au, 0x453f23e2u}) {
        config.game_mode = mode;
        f.game.InitializePhaseProcessor();
        expect(config.IsNetworkMultiplayer() && config.GetTurnPhaseType() == 11 &&
               f.turn.phases.size() == 1 && f.turn.HasDynamicTurnPhases(), "network configuration");
    }
}

void test_processor() {
    Fixture f;
    auto& g = f.game;
    auto& t = f.turn;
    expect(&g.autoplay_resume_as == &t.autoplay.resume_as && &g.local_observer == &t.local_observer,
           "initializer aliases the processor's autoplay and observer fields");
    t.active_count = 2;
    t.human_first_activated = true;
    t.processing_automation = 7;
    auto& last = t.players.back();
    last.major = last.automation_processed = last.turn_complete = last.game_turn_complete = true;
    last.phase_updates = last.turn_updates = last.ai_updates = 9;
    g.InitializePlayerProcessor();
    expect(t.active_count == 0 && !t.human_first_activated && t.processing_automation == -1 && last.major,
           "player processor resets counters and preserves roster");
    for (auto& p : t.players) {
        expect(p.needs_activation_event && p.needs_activation && p.first_activation &&
               !p.automation_processed && !p.turn_complete && !p.game_turn_complete &&
               !p.phase_updates && !p.turn_updates && !p.ai_updates, "activation flags");
    }
    t.phase = t.last_valid_phase = t.phase_time_limit = 9;
    t.segments.disabled = {true, false, true};
    g.InitializePhaseProcessor();
    expect(t.phase == -1 && t.last_valid_phase == 0xffffffffu && !t.phase_time_limit &&
           t.segments.disabled == std::vector<bool>(3, false) && f.calls == Calls{{turn_phase_data}},
           "phase data reset");
    t.autoplay = {true, true, true, true, 8};
    g.autoplay_resume_as = 2;
    g.InitializeAutoplay();
    expect(t.autoplay == GameCore::Game::Autoplay::Manager{false, false, false, false, -1} && g.autoplay_resume_as == -1,
           "autoplay sentinels");
    t.new_game = false;
    t.advance_turn = t.turn_complete = t.needs_update = true;
    g.processor.last_ai_turn = 98;
    g.InitializeProcessor();
    expect(t.new_game && !t.advance_turn && !t.turn_complete && t.needs_update &&
           g.processor.last_ai_turn == -1, "round flags and untouched update");
    for (Id id = 0; id < 64; ++id) {
        expect(g.processor.turn_order[id] == id && g.processor.last_initial_ai[id] == -1, "identity order");
    }
}

void test_player_lifecycle() {
    using K = PlayerManagerKind;
    using S = PlayerSignal;
    std::vector<K> started, ended;
    std::vector<S> connected, disconnected;
    struct Listener final : GameCore::Player::Component::IInstance {
        void Initialize(GameCore::Player::IInstance* owner) override { parent = owner; }
        void Reset() override {}
        K kind;
        std::vector<K>& start;
        std::vector<K>& end;
        Listener(K kind, std::vector<K>& start, std::vector<K>& end)
            : kind(kind), start(start), end(end) {}
        void InitializePlayer(Id id) override {
            expect(id == 5 || id == 64, "component receives its own player");
            start.push_back(kind);
        }
        void Uninitialize() override { end.push_back(kind); }
    };
    struct AIListener final : GameCore::AI::PlayerComponent {
        std::vector<K>& end;
        explicit AIListener(std::vector<K>& end) : end(end) {}
        void Initialize(GameCore::Player::IInstance*) override {}
        void Uninitialize() override { end.push_back(K::ai_governors); }
    };
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance game(parent, {});
    auto& manager = game.CreatePlayerManager();
    manager.RegisterComponent("Bonuses", [&] { return new Listener(K::bonuses, started, ended); });
    manager.RegisterComponent("Governors", [&] { return new Listener(K::governors, started, ended); });
    manager.RegisterComponent("Congress", [&] { return new Listener(K::congress, started, ended); });
    manager.RegisterAIComponent("AIGovernors", [&] { return new AIListener(ended); });
    Fixture f;
    auto& g = f.game;
    g.components = &game;
    g.InitializePlayerManager();
    f.slot(5);
    auto& lifecycle = g.player_lifecycle;
    lifecycle.definitions = {2, 3, 4, 5, 6, 1, 2, 2, 4};
    lifecycle.initialize = [&](K kind, const PlayerParameters& params) {
        auto& p = *g.GetPlayer(params.id);
        expect(!p.IsInitialized() && p.player_signals && p.in_use && p.id == params.id &&
               p.encountered_units == std::vector<bool>(2) &&
               p.revealed_features == std::vector<bool>(3) && p.found_continents == std::vector<bool>(4),
               "flags prepared before managers");
        expect(kind != K::bonuses && kind != K::governors && kind != K::congress,
               "registered component has priority");
        started.push_back(kind);
    };
    lifecycle.uninitialize = [&](K kind, Id id) {
        auto& p = *g.GetPlayer(id);
        expect(!p.initialized && !p.ever_alive && p.player_signals && p.archive_id == none &&
               p.encountered_units.empty() && p.revealed_features.empty() && p.found_continents.empty(),
               "shared state and discovery clear before manager teardown");
        expect(kind != K::bonuses && kind != K::governors && kind != K::ai_governors,
               "registered teardown has priority");
        ended.push_back(kind);
    };
    lifecycle.signal = [&](S signal, Id id, bool subscribe) {
        auto& p = *g.GetPlayer(id);
        expect(!p.IsInitialized() && p.player_signals && p.agendas.size() == 3,
               "listeners use the live player around the initialized interval");
        (subscribe ? connected : disconnected).push_back(signal);
    };
    auto& p = *g.AllocateInstance(5);
    expect(!p.IsInitialized() && p.GetStartingValues().GetLocation() == invalid, "default location");
    g.UninitializePlayerInstance(5);
    expect(ended.empty(), "uninitialized teardown returns immediately");
    auto& values = p.EditStartingValues();
    values.location = {1, 2};
    expect(p.GetStartingValues().GetLocation() == PlotCoord{1, 2}, "shared starting values");
    values.Uninitialize();
    expect(values.GetLocation() == invalid, "uninitialize location");
    values.location = {2, 3};
    values.Initialize();
    expect(values.GetLocation() == invalid, "initialize location");
    values.location = {4, 5};
    expect(g.InitializePlayerInstance(5, 6) && p.IsParticipant() && !p.IsObserver() &&
           p.IsInitialized() && p.archive_id == 0x120005 && p.location == invalid &&
           p.terrain_work_impassable == Ids(5) && p.random_event_no_unit_damage == Ids(6) &&
           p.opposing_damage == Ids(6) && p.agendas == Ids(3, -1) &&
           p.agenda_visibility == Ids(3, -1) && p.allowed_projects == Ids(2) &&
           p.hut_replacements == Ids(4, -1), "ordinary archive and definition arrays");
    const std::vector<S> signals{S::city_destroyed, S::city_liberated, S::city_loyalty_changed,
        S::player_defeated, S::levy_military, S::golden_age_changed, S::city_founded_new_continent,
        S::district_constructed, S::great_person_created};
    expect(g.InitializePlayerInstance(5, 9) && p.difficulty == 6 && connected == signals &&
           started == std::vector<K>{K::resources, K::stats, K::techs, K::treasury, K::eras,
               K::turns, K::events, K::bonuses, K::espionage, K::culture, K::diplomacy,
               K::religion, K::districts, K::cities, K::names, K::units, K::formations,
               K::goody_hut, K::trade, K::great_people_points, K::influence, K::quests,
               K::wmds, K::heroes, K::improvements, K::governors, K::cultural_identity,
               K::congress}, "startup and subscriptions once");
    p.hut_replacements[2] = 9;
    p.allowed_projects[0] = 42;
    p.allowed_improvements = p.avoided_events = {7};
    p.naval_districts.assign(1, GameCore::DistrictTypes{7});
    p.foreign_continent_units.assign(1, UnitPromotionClassTypes{7});
    p.chop_behaviors.push_back({1, true, 0, 4});
    p.additional_pillage.push_back({5, 4, 3, 9});
    p.location = {5, 5};
    p.random_event_no_unit_damage[2] = p.co2_reductions[3] = 6;
    g.UninitializePlayerInstance(5);
    g.UninitializePlayerInstance(5);
    expect(disconnected == signals && ended == std::vector<K>{K::ai_governors, K::formations,
               K::cities, K::names, K::districts, K::units, K::diplomacy, K::culture, K::religion,
               K::resources, K::stats, K::techs, K::treasury, K::eras, K::turns, K::events,
               K::goody_hut, K::trade, K::great_people_points, K::influence, K::quests, K::wmds,
               K::heroes, K::improvements, K::governors, K::cultural_identity, K::bonuses,
               K::espionage, K::events}, "teardown order and repeated event teardown");
    expect(!p.player_signals && p.in_use && !p.IsInitialized() && p.location == invalid &&
           p.allowed_projects == Ids(2) && p.hut_replacements == Ids(4, -1) &&
           p.allowed_improvements.empty() && p.avoided_events.empty() && p.foreign_continent_units.empty() &&
           p.naval_districts.empty() && p.chop_behaviors.empty() && p.additional_pillage.empty() &&
           p.agendas.empty() && p.agenda_visibility.empty() && p.random_event_no_unit_damage[2] == 6 &&
           p.co2_reductions[3] == 6, "instance cleanup preserves allocation and deferred arrays");
    g.InitializePlayerInstance(5, 2);
    expect(!p.random_event_no_unit_damage[2] && !p.co2_reductions[3], "reinitialize deferred arrays");
    started.clear();
    auto* scratch = g.GetScratchPlayer(false);
    expect(scratch->IsScratch() && scratch->archive_id == none && started.size() == 24 &&
           started[7] == K::bonuses && started.back() == K::heroes, "scratch omits final four managers");
    g.ReleaseScratchPlayer();
    g.UninitializePlayerManager();
}

void test_player_lifetime() {
    using K = PlayerManagerKind;
    Fixture f;
    auto& game = f.game;
    f.gameplay.Initialize(31);
    f.map_random.Initialize(93);
    game.InitializePlayerManager();
    auto& turn = game.turn_state(2);
    game.players[2].move_capital_project = 8;
    game.players[2].properties[99].Set(4);
    turn.turn_updates = 9;
    turn.needs_activation = true;
    std::vector<K> created, released;
    const std::vector<K> order{K::trade, K::units, K::cities, K::names, K::diplomacy, K::districts,
        K::culture, K::espionage, K::resources, K::scoring, K::stats, K::techs, K::religion,
        K::formations, K::goody_hut, K::eras, K::great_people_points, K::influence, K::quests,
        K::improvements, K::heroes, K::cultural_identity, K::treasury, K::turns};
    auto& lifecycle = game.player_lifecycle;
    lifecycle.construct = [&](K kind, GameCore::Player::Instance& p) {
        expect(!game.GetPlayer(2) && !game.PlayerCount() && p.id == 2 && p.game == &game &&
               !p.EditEvents() && !p.in_use && !p.player_signals && !p.initialized && turn.simultaneous &&
               !turn.active && !turn.alive && !turn.blocking_state && !p.score &&
               p.difficulty == -1 && p.move_capital_district == -1 && p.move_capital_project == -1 &&
               p.location == invalid && p.properties.empty() && !p.modifier, "unpublished constructor state");
        created.push_back(kind);
    };
    std::weak_ptr<GameEffects::Objects::ModifierObject> handle;
    std::weak_ptr<EventManager> events;
    lifecycle.destroy = [&](K kind, GameCore::Player::Instance& p) {
        expect(game.GetPlayer(2) == &p && game.PlayerCount() == 1 && game.allocation == Ids{-1} &&
               handle.expired() && p.properties.contains(10) && !events.expired() &&
               !game.GetSignals().players_met.Empty(), "manager release precedes member disposal");
        released.push_back(kind);
    };
    auto* p = game.AllocateInstance(2);
    events = p->events;
    auto* manager = p->GetCityManager();
    expect(manager && manager == p->m_pkCityAIManager && manager->m_pkPlayer == p &&
           !manager->IsInitialized() && !manager->Create() && !p->roster,
           "player owns a dormant city manager before a roster is available");
    std::weak_ptr<void> cityAI = manager->receiver_lifetime;
    expect(p->m_pkWMDs && &p->EditWMDs() == &p->GetWMDs(), "owned inventory is visible at publication");
    expect(created == order && p->EditEvents() && p->EditEvents()->owner == p &&
           turn.turn_updates == 9 && turn.needs_activation && turn.valid,
           "event manager exists at publication and processor state survives");
    p->EditDynamicProperties()[10].Set(3);
    p->SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(11));
    handle = p->GetModifierObject();
    p->InitializeListeners(f);
    expect(game.AllocateInstance(2) == p && created == order, "duplicate allocation");
    game.DeallocateInstance(-1, p);
    game.DeallocateInstance(2, nullptr);
    expect(released.empty() && !events.expired() && !handle.expired(), "rejected deallocation");
    game.DeallocateInstance(2, p);
    expect(cityAI.expired() && !p->GetCityManager(), "deallocation releases the city manager");
    expect(released == order && !p->m_pkWMDs && events.expired() && game.GetSignals().players_met.Empty() &&
           !game.GetPlayer(2) && !game.PlayerCount(), "raw disposal releases owned listeners");
    created.clear();
    expect(game.AllocateInstance(2) == p && created == order && p->EditEvents()->owner == p &&
           !f.gameplay.calls && f.gameplay.seed == 31 && !f.map_random.calls && f.map_random.seed == 93,
           "clean slot reuse without draws");
    expect(p->GetCityManager() && !p->GetCityManager()->m_cityAis.Capacity(), "reused player has a fresh city AI pool");
    auto retained = p->events;
    p->player_signals = std::make_unique<GameCore::Player::Signals>();
    auto token = std::make_shared<int>();
    std::weak_ptr<int> retained_signals = token;
    p->player_signals->tech_added.Subscribe([keep = std::move(token)](Id) {});
    p->InitializeListeners(f);
    lifecycle.destroy = {};
    game.DeallocateInstance(2, p);
    expect(retained_signals.expired() && game.GetSignals().players_met.Empty(),
           "retaining a diagnostic handle cannot keep subscriptions alive");

    // Exercise the two native lifetime operations without the allocation wrapper.
    created.clear();
    released.clear();
    lifecycle.destroy = [&](K kind, GameCore::Player::Instance& slot) {
        expect(slot.id == 2 && slot.game == &game && !slot.modifier && !events.expired(),
               "direct release still owns events after dropping the modifier");
        released.push_back(kind);
    };
    p->Construct(game, 2);
    events = p->events;
    expect(created == order && p->events && p->events->owner == p && !game.GetPlayer(2),
           "direct construction does not publish the slot");
    p->SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(12));
    handle = p->GetModifierObject();
    p->Destroy();
    expect(released == order && events.expired() && handle.expired() && !p->game && !p->events &&
           !f.gameplay.calls && f.gameplay.seed == 31 && !f.map_random.calls && f.map_random.seed == 93,
           "direct destruction clears the slot without draws");
}

void test_player_reset() {
    using K = PlayerManagerKind;
    Fixture f;
    auto& g = f.game;
    auto& lifecycle = g.player_lifecycle;
    f.slot(5);
    f.gameplay.Initialize(71);
    f.map_random.Initialize(82);
    g.InitializePlayerManager();
    bool rejected = false;
    try { g.players[5].Reset(); }
    catch (const std::logic_error&) { rejected = true; }
    expect(rejected && !g.GetPlayer(5) && g.allocation.empty(), "unbound simulator slot rejected");
    lifecycle.definitions = {3, 2, 3, 2, 1, 1, 0, 2, 1};
    auto& p = *g.ManagerInitializePlayer(5, 7);
    auto& turn = g.turn_state(5);
    p.InitializeListeners(f);
    auto* events = p.EditEvents();
    p.location = {1, 2};
    p.era = 3;
    p.game_era = 4;
    p.score = p.modifiers.golden_age_routes = p.move_capital_district = p.move_capital_project = 6;
    turn.active = p.circumnavigated = p.military_combat_adjacency = true;
    turn.simultaneous = false;
    turn.blocking_state = 12;
    turn.phase_updates = 7;
    p.encountered_units[1] = p.revealed_features[0] = p.found_continents[2] = true;
    p.agendas[0] = p.agenda_visibility[0] = p.random_event_no_unit_damage[0] = 3;
    p.opposing_damage[0] = p.co2_reductions[1] = p.terrain_work_impassable[0] = 7;
    p.allowed_projects[0] = p.hut_replacements[0] = 5;
    p.allowed_improvements = p.avoided_events = {9};
    p.naval_districts.assign(1, GameCore::DistrictTypes{9});
    p.foreign_continent_units.assign(1, UnitPromotionClassTypes{9});
    p.chop_behaviors.push_back({2, true, 0, 4});
    p.additional_pillage.push_back({5, 4, 3, 9});
    p.EditDynamicProperties()[13].Set(5);
    p.SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(27));
    lifecycle.definitions = {2, 1, 4, 3, 0, 0, 0, 3, 4};
    std::vector<K> reset;
    lifecycle.reset = [&](K kind, GameCore::Player::Instance& current) {
        expect(&current == &p && !p.IsParticipant() && !turn.alive && !turn.active &&
               !p.score && !p.modifiers.golden_age_routes && p.encountered_units == std::vector<bool>(2) &&
               p.revealed_features == std::vector<bool>(1) && p.found_continents == std::vector<bool>(4) &&
               p.hut_replacements == Ids{5} && p.allowed_projects == Ids{5,0} &&
               p.terrain_work_impassable == Ids{7,0} && !p.chop_behaviors.empty(),
               "manager reset between discovery and permission changes");
        if (kind == K::cultural_identity) lifecycle.definitions.terrain = 5;
        reset.push_back(kind);
    };
    f.calls.clear();
    expect(p.Reset() && reset == std::vector<K>{K::formations, K::cities, K::districts, K::units,
        K::diplomacy, K::culture, K::religion, K::bonuses, K::espionage, K::resources, K::stats,
        K::techs, K::treasury, K::eras, K::turns, K::goody_hut, K::trade, K::great_people_points,
        K::influence, K::quests, K::heroes, K::improvements, K::governors, K::cultural_identity},
        "reset order omits name, scoring and Congress managers");
    expect(p.terrain_work_impassable == Ids(5) && p.allowed_projects == Ids(3) &&
           p.hut_replacements == Ids(4, -1) && p.allowed_improvements.empty() && p.avoided_events.empty() &&
           p.foreign_continent_units.empty() && p.naval_districts.empty() && p.chop_behaviors.empty() &&
           p.era == -1 && p.difficulty == -1 && p.move_capital_district == -1 &&
           !p.circumnavigated && !p.military_combat_adjacency && turn.simultaneous && !turn.blocking_state,
           "definition sized arrays and shared clears");
    expect(g.GetPlayer(5) == &p && p.IsInitialized() && p.in_use && p.player_signals && p.archive_id == 0x120005 &&
           p.EditEvents() == events && !g.GetSignals().players_met.Empty() && p.location == PlotCoord{1, 2} &&
           p.game_era == 4 && p.move_capital_project == 6 && p.agendas == Ids{3} && p.agenda_visibility == Ids{3} &&
           p.random_event_no_unit_damage == Ids{3} && p.opposing_damage == Ids{7} && p.co2_reductions[1] == 7 &&
           p.additional_pillage.size() == 1 && p.additional_pillage[0].amount == 9 &&
           p.properties.at(13).AsInt() == 5 && p.modifier->GetInstanceId() == 27 && turn.phase_updates == 7 &&
           turn.human && turn.major && f.config.slots[5].alive && g.GetAlive() == Ids{5} && f.calls.empty(),
           "reset retains archive, listeners, properties, cached roster and non-reset arrays");
    lifecycle.reset = {};
    lifecycle.definitions = {};
    expect(p.Reset() && p.encountered_units.empty() && p.hut_replacements.empty() &&
           p.terrain_work_impassable.empty() && p.allowed_projects.empty(), "second reset with empty definitions");
    lifecycle.definitions.projects = 2;
    lifecycle.definitions.improvements = 3;
    g.UninitializePlayerInstance(5);
    expect(p.allowed_projects == Ids(2) && p.hut_replacements == Ids(3, -1) &&
           p.additional_pillage.empty() && p.agendas.empty() && g.GetSignals().players_met.Empty() &&
           !f.gameplay.calls && f.gameplay.seed == 71 && !f.map_random.calls && f.map_random.seed == 82,
           "teardown rebuilds current indices and removes remaining state without draws");
}

void test_player_parameters() {
    PlayerParameters params;
    expect(params.id == -1 && params.difficulty == -1 && params.alive && !params.scratch &&
           !params.observer && !params.candidate && !params.serialization, "default player parameters");
    Fixture f;
    auto& g = f.game;
    g.InitializePlayerManager();
    params.alive = false;
    params.id = 3;
    auto& p = *g.ManagerInitializePlayer(params);
    expect(!f.turn.players[3].alive && p.IsParticipant() && f.saw(alive_configuration),
           "inactive participant still records history");
    f.calls.clear();
    for (Id id : {4, 5, 6}) {
        params.id = id;
        params.observer = id == 4;
        params.candidate = id == 5;
        params.serialization = id == 6;
        f.config.slots[id].alive = true;
        auto& other = *g.ManagerInitializePlayer(params);
        expect(other.IsObserver() == (id == 4) && other.IsParticipant() == (id != 4) &&
               (other.archive_id == none) == (id == 4) && f.config.slots[id].alive &&
               !f.saw(alive_configuration), "observer, candidate and load bypass alive writes");
    }
    auto& turn = f.turn.players[3];
    turn.alive = turn.active = p.circumnavigated = p.military_combat_adjacency = true;
    p.modifiers.tiles = p.modifiers.scenario_scores[2] = p.modifiers.healing_from_dispersal = 6;
    p.move_capital_project = p.move_capital_district = p.difficulty = p.score = turn.blocking_state = 8;
    p.SharedClears(turn);
    expect(!turn.alive && !turn.active && turn.simultaneous && !turn.blocking_state &&
           !p.circumnavigated && !p.military_combat_adjacency && !p.score && !p.IsParticipant() &&
           !p.modifiers.tiles && !p.modifiers.scenario_scores[2] && !p.modifiers.healing_from_dispersal &&
           p.move_capital_district == -1 && p.difficulty == -1 && p.move_capital_project == 8 &&
           p.IsInitialized(), "shared clears preserve project and initialized flag");
}

void test_bonus_components() {
    using B = GameCore::Player::Bonuses;
    Fixture f;
    const Hash keys[]{0x8001, 0x9002};
    B unbound(keys);
    expect(!unbound.m_pPlayer && unbound.active && unbound.FlatBonuses().size() == 2 &&
           unbound.GetTypeHash(1) == keys[1] && !unbound.FlatBonuses()[1],
           "bonus constructor resets flat entries before binding a player");
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance components(parent, {});
    auto& manager = components.CreatePlayerManager();
    B::Register(manager, "Bonuses", [&] { return new B(keys); });
    using Governors = GameCore::Player::Governors;
    using Congress = GameCore::Player::Congress;
    f.game.components = &components;
    f.game.InitializePlayerManager();
    expect(!B::Get(manager, 3) && manager.entries.size() == 3, "empty bonus slot and factory replacement");
    auto* player = f.game.ManagerInitializePlayer(3, 1);
    auto& row = manager.roster[3];
    auto* governors = Governors::Edit(manager, 3);
    auto* congress = Congress::Edit(manager, 3);
    expect(governors && governors->m_pPlayer.get() == player && congress && congress->m_pPlayer.get() == player &&
           congress->m_syncArchive.GetID() == 0x540003, "player initialization binds both registered owners");
    governors->SetTargetGovernor(4);
    congress->ChangeDiplomaticFavor(7, -1);
    auto* component = B::Edit(manager, 3);
    expect(component && component == B::Get(manager, 3) && component == B::Get(manager, &row) &&
           component == B::Get(manager, row) && component == B::Edit(manager, row) &&
           component == B::Edit(manager, &row) &&
           component->m_pPlayer == player && component->m_syncArchive.GetID() == 0x130003 &&
           component->GetTypeIndex(keys[1]) == 1, "registered bonus component binds the live player");
    player->ChangeNumberOfModifiedCityTiles(4);
    expect(player->modifiers.tiles == 4, "component modifies player state");
    component->ChangeFlatBonus(GameCore::GovernmentBonusTypes(keys[0]), 9);
    expect(component->GetFlatBonus(GameCore::GovernmentBonusTypes(keys[0])) == 9 && player->Reset() &&
           !player->modifiers.tiles && !component->GetFlatBonus(GameCore::GovernmentBonusTypes(keys[0])) &&
           component->m_syncArchive.GetID() == 0x130003, "bound bonus reset retains its archive");
    expect(governors->GetTargetGovernor() == -1 && congress->favor == 7, "reset skips Congress");
    f.game.UninitializePlayerInstance(3);
    expect(component->m_syncArchive.GetID() == UINT32_MAX, "component teardown");
}

void test_player_components() {
    Fixture f;
    std::vector<std::string> created;
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance game(parent, {});
    auto& manager = game.CreatePlayerManager();
    for (const auto* name : {"Bonuses", "Governors", "Congress"}) {
        manager.RegisterComponent(name, [&, name]() -> GameCore::Player::Component::IInstance* {
            created.push_back(name);
            if (std::string_view(name) == "Bonuses") return GameCore::Player::Bonuses::Create();
            if (std::string_view(name) == "Governors") return GameCore::Player::Governors::Create();
            return GameCore::Player::Congress::Create();
        });
    }
    manager.RegisterAIComponent("AIGovernors", [&] {
        created.push_back("AIGovernors");
        return GameCore::AI::Governors::Create();
    });
    auto& g = f.game;
    g.components = &game;
    g.InitializePlayerManager();
    auto& roster = manager.roster;
    auto* first = g.AllocateInstance(3);
    expect(first && first == g.GetPlayer(3) && manager.allocated == 1 &&
           created == std::vector<std::string>{"Bonuses","Governors","Congress","AIGovernors"} &&
           !f.saw(Step::create_player_components), "separate player factory passes");
    auto& attached = roster[3];
    expect(attached.GetComponentCount() == 3 && attached.GetAIComponentCount() == 1 &&
           attached.EditComponentByIndex(2) && attached.EditAIComponentByIndex(0) &&
           attached.EditComponentByIndex(2) == attached.GetComponentByIndex(2) &&
           attached.EditAIComponentByIndex(0) == attached.GetAIComponentByIndex(0) &&
           !attached.GetComponentByIndex(3) && !attached.EditComponentByIndex(UINT32_MAX) &&
           !attached.GetAIComponentByIndex(UINT32_MAX) && !attached.EditAIComponentByIndex(1),
           "player component bounds");
    created.clear();
    expect(g.AllocateInstance(3) == first && created.empty(), "duplicate allocation returns immediately");
    roster[64].AddComponent(GameCore::Player::Bonuses::Create());
    g.AllocateInstance(64);
    expect(manager.allocated == 1 && roster[64].GetComponentCount() == 1 &&
           created == std::vector<std::string>{"AIGovernors"}, "scratch skips ordinary count");
    g.DeallocateInstance(3, first);
    expect(!manager.allocated && !attached.GetComponentCount() && !attached.GetAIComponentCount(),
           "slot release clears both component arrays");
    created.clear();
    roster[2].AddComponent(static_cast<GameCore::AI::PlayerComponent*>(nullptr));
    g.AllocateInstance(2);
    expect(manager.allocated == 1 && g.allocation.front() == 2 && roster[2].GetAIComponentCount() == 1 &&
           !roster[2].GetAIComponentByIndex(0) &&
           created == std::vector<std::string>{"Bonuses","Governors","Congress"},
           "reused slot skips existing AI entries even when null");
    manager.RegisterComponent("Governors", [] { return nullptr; });
    manager.RegisterAIComponent("AIGovernors", [] { return nullptr; });
    expect(roster[2].GetComponentByIndex(1), "replacing a factory preserves live products");
    created.clear();
    g.AllocateInstance(3);
    expect(attached.GetComponentCount() == 3 && attached.GetAIComponentCount() == 1 &&
           !attached.GetComponentByIndex(1) && !attached.GetAIComponentByIndex(0) &&
           created == std::vector<std::string>{"Bonuses","Congress"},
           "reallocation uses the current factories and preserves null slots in both arrays");
    g.UninitializePlayerManager();
    expect(!manager.allocated && !attached.GetComponentCount() && !attached.GetAIComponentCount() &&
           !roster[64].GetAIComponentCount() && !roster[2].GetComponentCount(),
           "teardown releases scratch and normal storage");
}

void test_component_startup() {
    struct Listener final : GameCore::Game::Component::IInstance {
        std::vector<std::string>& events;
        std::string name;
        Listener(std::vector<std::string>& events, std::string name) : events(events), name(name) {}
        void Initialize(GameCore::Game::IInstance* game) override {
            parent = game;
            Initialize();
        }
        void Initialize() override { events.push_back("init " + name); }
        void InitializeNewGame() override { events.push_back("start " + name); }
        void Uninitialize() override { events.push_back("end " + name); }
    };
    Fixture f;
    std::vector<std::string> events;
    GameCore::XP2::Context::Instance parent;
    GameCore::XP2::Game::Instance game(parent, [&](Components::Group, std::string_view name) {
        return [&, text = std::string(name)] {
            return std::make_unique<Listener>(events,text);
        };
    });
    game.resolve_game = [&](std::string_view name) {
        return [&, text = std::string(name)] { return new Listener(events, text); };
    };
    game.RegisterComponents();
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    f.game.components = &game;
    expect(!f.game.IsInitialized(), "no implicit game initialization in component creation");
    f.game.InitializeGameInstance();
    expect(f.game.IsInitialized() && !f.saw(Step::rules) && !f.saw(Step::initialize_component) &&
           !f.saw(Step::game_component), "live component registry takes over from the supplied slots");
    expect(events.size() == 88 && events[0] == "init APPEAL" && events[19] == "init YIELDS" &&
           events[20] == "init UnitManager" && events[53] == "init BoostManager" &&
           events[54] == "start UnitManager" && events.back() == "start BoostManager",
           "rules, base components and new-game pass");
    expect(f.game.InitializeGame() && events.size() == 88, "no repeated component initialization");
    game.UninitializeComponents();
    expect(events[88] == "end BoostManager" && events.back() == "end UnitManager", "reverse game cleanup");
    game.rules->Uninitialize();
    expect(events[122] == "end APPEAL" && events.back() == "end YIELDS", "forward rules cleanup");
}

void test_operation_registration() {
    Fixture f;
    f.components = 1;
    using namespace UnitOperations;
    // These seven operations have no world dependency.
    const std::set<Hash> builtins{SkipTurn::move_to_hash, 0x411ac6df, 0x1124b3d3, 0x324e52e7,
                                  0x41df0e9f, SkipTurn::skip_hash, 0xfd89387a};
    std::vector<GameCore::Definition::UnitOperation> definitions;
    for (auto hash : builtins) definitions.push_back({hash});
    for (Hash hash : {0x4885d724u, 0xd1fde2e6u, 0x5eea3a1au, 0xcfb9b561u, 0x8c676517u})
        definitions.push_back({hash});
    const Definitions rows(std::move(definitions));
    Registry registry(rows);
    f.game.operations = &registry;
    Worlds worlds{};
    f.game.operation_worlds = &worlds;
    std::vector<Hash> external, replacements;
    f.observe = [&](Step step) {
        if (step == initialize_component) registry.Initialize();
        if (step == register_xp2_commands)
            expect(registry.SlotCount() == rows.size() && !registry.GetHandler(0),
                   "registration follows the base manager pass");
    };
    worlds.factory = [&](Hash hash, bool replacement) {
        expect(f.saw(register_xp2_commands) && registry.GetHandlerFromHash(SkipTurn::move_to_hash),
               "first factory follows Move To");
        if (replacement) {
            expect(registry.GetHandlerFromHash(hash), "earlier handler still visible during creation");
            replacements.push_back(hash);
        }
        if (hash == 0xd1fde2e6)
            expect(bool(registry.GetHandlerFromHash(SkipTurn::skip_hash)) == replacement,
                   "Skip Turn falls between both Remove Feature registrations");
        external.push_back(hash);
        return std::make_unique<GameCore::Unit::Operations::BaseHandler>(hash);
    };
    f.game.InitializeComponents();
    auto hashes = builtins;
    hashes.insert(external.begin(), external.end());
    expect(external.size() + builtins.size() == 70 && hashes.size() == 66,
           "all registrations attempted even when definitions are missing");
    expect(external[5] == 0x98eca9ea && external[23] == 0xd1fde2e6 && external[29] == 0x4885d724 &&
           external[51] == 0xa590ba46 && external[60] == 0xa92585ad &&
           external[61] == 0x6e290af6 && external[62] == 0x8c676517, "external registration order");
    expect(replacements == std::vector<Hash>{0xd1fde2e6, 0xcfb9b561, 0x4885d724, 0x5eea3a1a},
           "XP2 override order");
    for (Hash i = 0; i < rows.size(); ++i)
        expect(registry.GetHandlerHash(i) == rows.At(i)->hash, "loaded definition order retained");
    expect(f.gameplay.calls == 0 && f.map_random.calls == 0, "registration has no draws");
}

void test_game_setup() {
    Fixture f;
    auto& g = f.game;
    auto& r = f.gameplay;
    r.calls = r.resets = r.locks = 4;
    Initializer::InitializeSyncRandomSeed(nullptr, 3);
    Initializer::InitializeSyncRandomSeed(&r, -1);
    expect(g.GetRandomSeed() == none && !r.calls && !r.resets && !r.locks, "context initialize");
    g.SetRandomSeed(2);
    expect(g.GetRandNum(3) == 1 && g.GetRandomSeed() == 2207042835u && r.calls == 1 && r.resets == 1,
           "sync stream forwarding");
    f.components = 2;
    g.InitializeBaseComponents();
    expect(f.calls == Calls{{initialize_component, 0}, {initialize_component, 1}}, "component pass");
    f.calls.clear();
    g.InitializeComponents();
    expect(f.calls == Calls{{initialize_component, 0}, {initialize_component, 1},
           {register_xp2_commands}}, "XP2 registration after base");
    f.calls.clear();
    f.components = 0;
    g.game_state_locks = 5;
    r.Lock();
    f.config.turn_limit = 0x026a0850;
    f.config.max_turns = 12;
    f.turn.turn = 99;
    f.observe = [&](Step) { expect(g.initializing && !g.game_state_locks && r.locks == 2, "lock during setup"); };
    expect(g.InitializeGame() && g.initialized && !g.initializing && r.locks == 1 &&
           f.turn.turn == 1 && g.max_turns == 12, "initial setup");
    expect(f.calls == Calls{{create_signals}, {create_game_effects}, {global_parameters}, {Step::capabilities},
        {rules}, {subscribe_map_initialized}, {formation_movement}, {trade_movement},
        {uninitialize_global_ai}, {initialize_map_manager}, {turn_phase_data}, {Step::messages},
        {diplomacy}, {deals}, {operations}, {combat}, {victory_manager}, {game_summary},
        {subscribe_lua}, {register_xp2_commands}}, "game manager order");
    f.calls.clear();
    f.turn.turn = 23;
    expect(g.InitializeGame() && f.calls.empty() && f.turn.turn == 23, "setup once");
    f.observe = {};
    f.config.start_year = -1000;
    g.InitializeGameInstance();
    expect(r.seed == 2207042835u && r.resets == 1 && r.calls == 1 && f.turn.turn == 76 &&
           f.calls == Calls{{reset_boosts}, {analysis}}, "nonzero stream preserved");
    Fixture fresh;
    fresh.ai = true;
    fresh.config.start_era = 0x9999;
    fresh.gameplay.calls = 7;
    fresh.components = 1;
    fresh.observe = [&](Step step) {
        if (step == reset_boosts) expect(!fresh.gameplay.seed && fresh.config.start_era == ancient,
                                    "boost before seed");
        if (step == game_component) {
            expect(fresh.gameplay.seed == 591941 && !fresh.gameplay.locks, "component sees seed");
            fresh.components = 2;
        }
    };
    Simulation::Messages::Manager delivery;
    fresh.game.messages = &delivery;
    fresh.game.InitializeGameInstance();
    expect(delivery.Registered() == 19 && !fresh.saw(Step::messages), "live message manager");
    expect(fresh.gameplay.resets == 2 && fresh.gameplay.calls == 7 && fresh.saw(initialize_global_ai),
           "zero seed reset preserves calls");
    expect(Calls(fresh.calls.end() - 5, fresh.calls.end()) == Calls{{reset_boosts}, {game_component, 0},
           {game_component, 1}, {analysis}, {ai_analyzers}}, "live component count");
}

void test_global_startup() {
    using GameCore::Context::Globals;
    auto* oldGame = Globals::GetGame();
    auto* oldContext = Globals::GetContext();
    for (bool enabled : {false, true}) {
        Fixture f;
        f.ai = enabled;
        f.slot(1);
        Test::DefinitionContext catalog(f.game);
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        Test::BehaviorTreeGame active(&catalog.global_ai);
        using namespace GameCore::AI;
        auto& nodes = const_cast<GameCore::Definition::NodeDefinitionCollection&>(
            catalog.context.m_pkDefinitions->GetNodeDefinitionDefinitions());
        auto row = std::make_unique<GameCore::Definition::NodeDefinition>();
        row->SetNodeType("Notify Owner");
        row->SetCollectionIndex(0);
        nodes.push_back(std::move(row));
        auto& variants = Operation::ms_kVariantManager;
        Data::TypedVariantManager unrelated;
        unrelated.RegisterKey("SameKey");
        variants.RegisterKey("SameKey");
        Operation::OperationEvaluator::ShutdownGame();
        expect(variants.names.empty() && unrelated.names.size() == 1, "operation registry is isolated");
        variants.RegisterKey("NextGame");
        struct CountJob final : Platform::Job {
            int runs{};
            void Execute(std::uint32_t) override { ++runs; }
        } queued, current;
        auto& ai = catalog.global_ai;
        expect(!ai.m_aiJobList, "detached AI starts without a job list");
        ai.SubmitJob(queued, "Detached");
        auto* components = std::exchange(active.game.components, nullptr);
        ai.Initialize();
        active.game.components = components;
        const auto list = ai.m_aiJobList;
        ai.SubmitJob(current, "Current");
        ai.Initialize();
        ai.RunJobs();
        ai.WaitForJobs();
        expect(list && list == ai.m_aiJobList && current.runs == 1 && !queued.runs,
               "activation replaces detached jobs once and preserves active submissions");
        expect(catalog.global_ai.IsInitialized() && variants.names.size() == 1 &&
               BehaviorTree::Factory::Get().definitionIndex(BehaviorTree::NODE_TYPE::NT_NOTIFY_OWNER) == 0,
               "global startup binds node indices before the prototype factory loads");
        f.observe = [&](Step step) {
            if (step == initialize_map_manager)
                expect(catalog.global_ai.IsInitialized() == enabled, "AI gate before map startup");
        };
        f.game.InitializeGame();
        expect(variants.names.empty(), "shutdown clears operation keys across game resets");
        expect(!f.saw(uninitialize_global_ai) && !f.saw(initialize_global_ai) &&
               f.game.GetSignals().combat_occurred.Empty() == !enabled, "bound AI replaces lifecycle hooks");
        bool initialized = false;
        f.game.GetSignals().player_initialized.Subscribe([&](auto* player) {
            initialized = player == &f.game.players[1] && player->initialized;
        });
        f.game.InitializePlayers();
        expect(initialized && !f.saw(wait_ai_jobs) && !f.gameplay.GetCallCount(), "participant after AI wait");
        f.slot(2, 0xc2577075, 1);
        f.game.InitializePlayer(2);
        auto& npc = f.game.players[2];
        expect(npc.owned_ai_systems && bool(npc.ai_control) == enabled &&
               bool(npc.unit_planning) == enabled && !f.game.players[1].owned_ai_systems,
               "NPC construction precedes guarded activation and leaves majors external");
        if (enabled) {
            expect(npc.ai_control->owner == &npc && npc.ai_control->IsInitialized() &&
                   npc.unit_planning->IsInitialized() && npc.influence_map->boundTo(npc) &&
                   npc.culture_ai->boundTo(npc) && npc.GetDiplomaticAI().GetPlayer() == &npc &&
                   npc.grand_strategic_ai->boundTo(npc) && npc.GetHomelandAI().IsInitialized() &&
                   npc.research_ai->IsInitialized() && npc.GetTacticalAI().IsInitialized() &&
                   npc.behavior_trees->GetOwner() == &npc,
                   "constructed minor activates owned managers without a roster");
            auto* control = npc.ai_control;
            npc.InitializeAiSystems();
            expect(control == npc.ai_control && !f.gameplay.GetCallCount(), "repeat keeps NPC control and RNG");
        }
        npc.Destroy();
        expect(!npc.owned_ai_systems && !npc.ai_control && !npc.unit_planning, "release NPC managers");
        catalog.global_ai.Uninitialize();
        expect(!ai.m_aiJobList && ai.indices.behavior_tree_nodes.empty(), "release activation services");
        Globals::ms_pkCurrentGame = oldGame;
        Globals::ms_pkCurrentContext = oldContext;
    }
}

void test_bound_game_components() {
    Fixture f;
    f.slot(1);
    f.config.sync_seed = 2;
    f.components = 3;
    GameCore::Game::Capabilities::Manager rules;
    rules.Initialize(Simulation::Capabilities::Rules{{0x7237dec9}});
    rules.engine = [&](Id id, Hash hash) {
        expect(id == 1 && hash == 0x7237dec9 && f.game.initializing, "participant allowance");
        return 4;
    };
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    techs.definitions = {{25}};
    culture.definitions = {{20}};
    techs.definitions[0].random_costs = {60, 70};
    culture.definitions[0].random_costs = {90, 100};
    ResearchComponents graphs{culture, techs, 0, 2};
    Research::BoostWorld world{techs, culture};
    GameCore::Boost::Manager boosts;
    boosts.Subscribe(world);
    bool reset = false;
    boosts.handles = {[&] {
        expect(!f.gameplay.seed && !f.game.initializing && f.turn.turn == 1, "reset before seed");
        reset = true;
    }};
    f.game.graphs = &graphs;
    f.game.capability_manager = &rules;
    f.game.boosts = &boosts;
    f.observe = [&](Step step) {
        if (step == game_component)
            expect(reset && f.calls.back().first == 1 && culture.GetCivicCost(0) == 100 &&
                   techs.nodes.empty() && f.gameplay.calls == 1, "intermediate component order");
    };
    f.game.InitializeGameInstance();
    expect(reset && boosts.world == &world && rules.GetAllowance(1, 0x7237dec9) == 4 &&
           !f.saw(Step::capabilities) && !f.saw(reset_boosts) && f.saw(game_component) &&
           techs.GetTechCost(0) == 60 && f.gameplay.calls == 2 && f.gameplay.seed == 1495354192u &&
           !f.map_random.calls, "graph order and gameplay draw sequence");
}

void test_roster_queries() {
    Fixture f;
    auto& g = f.game;
    f.slot(5);
    f.slot(1, free_cities, 1);
    f.slot(2, barbarian, 1);
    f.slot(4, 0xc2577075, 1);
    f.slot(3, 0x7788, 1);
    f.config.slots[5].team = 7;
    expect(!g.IsPlayerManagerInitialized() && !g.IsMajor(5) && !g.IsHuman(5) &&
           !g.IsBarbarian(2) && !g.IsFreeCities(-1) && !g.IsMinor(64), "unallocated players");
    g.InitializePlayerManager();
    for (auto id : {5, 2, 3, 4, 1}) g.ManagerInitializePlayer(id, 0);
    g.InitializeAliveState(5, false);
    g.InitializeLists();
    expect(g.IsPlayerManagerInitialized() && g.IsHuman(5) && g.IsMajor(5) &&
           g.IsBarbarian(2) && g.IsFreeCities(1) && !g.IsHuman(2) &&
           g.IsMinor(4) && !g.IsMinor(3) && g.lists.minors == Ids{3, 4},
           "allocated dead major and strict minor type versus residual list");
    const auto* members = g.GetTeamPlayers(GameCore::TeamTypes(7));
    expect(members && *members == GameCore::Player::List{&g.players[5]} && g.GetListTeamID(members) == GameCore::TeamTypes(7) &&
           g.GetListTeamID(g.GetTeamPlayers(GameCore::TeamTypes(8))) == GameCore::TeamTypes(-1) && g.lists.teams.size() == 1,
           "missing team lookup is read only");
    auto& empty = g.EditTeamPlayers(GameCore::TeamTypes(8));
    expect(g.GetTeamPlayers(GameCore::TeamTypes(8)) == &empty && g.GetListTeamID(&empty) == GameCore::TeamTypes(-1), "empty team");
    f.config.slots[5].team = 9;
    f.config.slots[5].SetAsAI();
    expect(g.GetListTeamID(members) == GameCore::TeamTypes(9) && !g.IsHuman(5), "live first member configuration");
    g.ClearLists();
    expect(!g.GetTeamPlayers(GameCore::TeamTypes(7)) && g.lists.ever_alive.empty() && g.lists.alive.empty() &&
           g.processor.alive_order.empty() && g.IsMajor(5), "clear preserves allocation");
    g.InitializeLists();
    expect(g.GetTeamPlayers(GameCore::TeamTypes(9)) && g.lists.alive == Ids{2, 3, 4, 1}, "rebuild after team change");
}

void test_player_identity() {
    Fixture f;
    f.slot(7);
    auto& g = f.game;
    g.InitializePlayerManager();
    const auto* allocated = g.AllocateInstance(7);
    expect(allocated->GetID() == 7 && !allocated->IsInitialized(), "construction sets the player ID");
    auto& p = *g.ManagerInitializePlayer(7, 1);
    expect(p.GetID() == 7 && p.GetLevel(f.config) == major && !p.IsFreeCities(f.config),
           "allocated identity and live level");
    auto& slot = f.config.slots[7];
    slot.level = free_cities;
    expect(p.GetLevel(f.config) == free_cities && p.IsFreeCities(f.config) && g.IsFreeCities(7),
           "manager sees a changed level");
    MinorCivBonuses bonuses;
    bonuses.leader_bonus[0x1111] = "bonus";
    bonuses.indices["bonus"] = 5;
    expect(p.GetMinorCivBonus(f.config, bonuses) == 5, "leader hash to bonus index");
    slot.leader = 0;
    expect(p.GetMinorCivBonus(f.config, bonuses) == 5, "leader index resolves to base type hash");
    for (auto missing : {none, 0x1234u, 0x1112u}) {
        slot.leader = missing;
        expect(p.GetMinorCivBonus(f.config, bonuses) == -1, "absent leader or expansion row");
    }
    bonuses.leader_bonus[0x1112] = "unknown";
    expect(p.GetMinorCivBonus(f.config, bonuses) == -1, "unresolved bonus name");
    expect(!p.HasCombatAdjacency() && !p.HasFoundAnyNewContinent(), "fresh flags");
    p.military_combat_adjacency = true;
    p.found_continents = {false, true, false};
    expect(p.HasCombatAdjacency() && !p.HasFoundAnyNewContinent(), "one continent is insufficient");
    p.SetHasFoundContinent(2, true);
    expect(p.HasFoundAnyNewContinent(), "two known continents");

    expect(&p.GetAgendas() == &p.agendas && p.GetVisibilityForAgenda(9) == -1, "empty agenda list");
    p.agendas = {8, -1, 9, 9};
    p.agenda_visibility = {0, 2, 4, 3};
    expect(p.GetVisibilityForAgenda(-1) == 2 && p.GetVisibilityForAgenda(9) == 4 &&
           p.GetVisibilityForAgenda(10) == -1, "first match including the sentinel, and missing ID");
    GameCore::Map::Player::Visibility::Manager sight(g);
    sight.Initialize(10, 6, true, false);
    auto& writable = p.EditVisibility(sight);
    writable.SetGroupRevealed(Visibility::own, 3, true);
    expect(&p.GetVisibility(sight) == &writable && writable.GetPlayerID() == 7 &&
           p.GetVisibility(sight).IsRevealedToGroup(Visibility::own, 3), "same player sight layers");
    auto& scratch = *g.GetScratchPlayer(false);
    expect(scratch.GetID() == 64 && &scratch.GetVisibility(sight) == &sight.GetVisibility(-1),
           "scratch reads the unmatched-player cache");
    expect(f.gameplay.calls == 0, "identity lookups do not draw randomness");
}

void test_player_ownership() {
    Fixture f;
    auto& g = f.game;
    g.InitializePlayerManager();
    auto& p = *g.AllocateInstance(3);
    const auto& read = p;
    expect(!read.GetModifierObject() && read.GetDynamicProperties().empty(), "empty owned state");
    auto& properties = p.EditDynamicProperties();
    properties[7].Set(-5);
    expect(&read.GetDynamicProperties() == &properties && read.GetDynamicProperties().at(7).AsInt() == -5,
           "read current properties");
    auto object = std::make_shared<GameEffects::Objects::ModifierObject>(8);
    std::weak_ptr<GameEffects::Objects::ModifierObject> first = object;
    read.SetModifierObject(std::move(object));
    auto held = read.GetModifierObject();
    expect(!object && held->GetInstanceId() == 8 && held.use_count() == 2,
           "setter takes ownership and getter copies the shared handle");
    read.SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(9));
    expect(held.use_count() == 1 && read.GetModifierObject()->GetInstanceId() == 9,
           "old handle remains valid across replacement");
    held.reset();
    expect(first.expired(), "replaced object released");
    read.SetModifierObject(nullptr);
    expect(!read.GetModifierObject(), "explicit clear");
    read.SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(10));
    first = read.GetModifierObject();
    g.DeallocateInstance(3, &p);
    expect(first.expired() && g.AllocateInstance(3)->GetDynamicProperties().empty(),
           "reused slots start without properties or modifiers");
}

void test_component_ownership() {
    Ids order;
    struct Owned final : GameCore::Player::Component::IInstance {
        void Initialize(GameCore::Player::IInstance* owner) override { parent = owner; }
        void Reset() override {}
        void Uninitialize() override {}
        Ids& order;
        Id index;
        Owned(Ids& order, Id index) : order(order), index(index) {}
        ~Owned() override { order.push_back(index); }
    };
    struct AI final : GameCore::AI::PlayerComponent {
        Ids& order;
        Id index;
        AI(Ids& order, Id index) : order(order), index(index) {}
        ~AI() override { order.push_back(index); }
        void Initialize(GameCore::Player::IInstance*) override {}
        void Uninitialize() override {}
    };
    {
        static_assert(std::has_virtual_destructor_v<GameCore::Player::IInstance>);
        auto components = std::make_unique<GameCore::Player::IInstance>();
        expect(!components->GetComponentCount() && !components->GetAIComponentCount(),
               "both owned vectors start empty");
        components->AddComponent(new Owned(order, 1));
        components->AddComponent(new Owned(order, 2));
        components->AddComponent(new AI(order, 3));
        components->AddComponent(new AI(order, 4));
    }
    expect(order == Ids{4, 3, 2, 1}, "release second vector first and entries from back to front");
}

void test_player_lookup() {
    Fixture f;
    auto& g = f.game;
    const auto& read = g;
    auto& c = f.config;
    g.InitializePlayerManager();
    f.slot(7);
    f.slot(3);
    expect(!g.GetPlayer(7) && !read.GetPlayer(7) && !g.GetPlayer(64), "null before allocation");
    auto* first = g.AllocateInstance(7);
    expect(g.GetPlayer(7) == first && read.GetPlayer(7) == &g.players[7] &&
           !g.GetPlayer(0) && !first->WasEverAlive() && !first->IsScratch(),
           "direct ID lookup before initialization");
    expect(&c.GetPlayerConfiguration(63) == &c.slots[63] &&
           &c.GetPlayerConfiguration(64) == &c.fallback &&
           &c.GetPlayerConfiguration(UINT32_MAX) == &c.fallback &&
           &g.GetConfiguration(7) == &c.slots[7] && &g.GetConfiguration(-1) == &c.fallback &&
           g.GetTeam(7) == -1 && c.slots[7].GetTeam() == -1, "configuration and absent team");
    c.slots[7].team = 777;
    g.ManagerInitializePlayer(7, 0);
    g.ManagerInitializePlayer(3, 1);
    expect(g.GetTeam(7) == 777 && c.slots[7].GetTeam() == 777 &&
           &g.GetAlive() == &g.lists.alive && &g.GetAliveMajors() == &g.lists.majors &&
           g.GetAliveMajors() == Ids{7, 3} && g.GetAliveMajorsCount() == 2 &&
           f.turn.players[7].IsAlive(), "ordered major reference and current flag");
    g.InitializeAliveState(7, false);
    c.slots[7].alive = true;
    c.slots[7].team = 5;
    expect(!f.turn.players[7].IsAlive() && g.GetPlayer(7) == first && first->WasEverAlive() &&
           g.GetTeam(7) == 5 && g.GetAliveMajorsCount() == 2, "life, allocation and cached list differ");
    g.InitializeLists();
    expect(g.GetAliveMajors() == Ids{3} && g.GetAliveMajorsCount() == 1 &&
           *g.GetTeamPlayers(GameCore::TeamTypes(5)) == GameCore::Player::List{&g.players[7]}, "rebuild with live team for eliminated player");
}

void test_player_lists() {
    Fixture f;
    auto& g = f.game;
    g.InitializePlayerManager();
    const auto& alive = g.GetAliveIDs();
    const auto& teams = g.GetTeamPlayersMap();
    const auto& ever = g.GetWasEverAliveIDs();
    expect(alive.empty() && teams.empty() && ever.empty() &&
           !g.GetAliveMinorsCount() && !g.GetWasEverAliveCount(), "empty roster views");
    f.slot(9);
    f.slot(5, 0x7788);
    f.slot(1, barbarian);
    f.slot(2);
    f.slot(3, free_cities);
    f.slot(4, 0x7788);
    f.config.slots[2].team = f.config.slots[5].team = f.config.slots[9].team = 11;
    for (Id id : {9, 5, 1, 2, 3, 4}) g.ManagerInitializePlayer(id, 0);
    g.InitializeAliveState(5, false);
    g.InitializeAliveState(9, false);
    expect(alive == Ids{9, 5, 1, 2, 3, 4} && g.GetAliveMinorsCount() == 2,
           "life changes await list refresh");
    g.InitializeLists();
    expect(alive == Ids{1, 2, 3, 4} && g.GetAliveMajorIDs() == Ids{2} &&
           g.GetAliveMinorIDs() == Ids{4} && g.GetAliveBarbarianIDs() == Ids{1} &&
           g.GetAliveFreeCityIDs() == Ids{3}, "alive ID lists preserve allocation order");
    expect(g.GetAliveMinors() == Ids{4} && g.GetAliveMinorsCount() == 1 &&
           g.GetAliveBarbarians() == Ids{1} && g.GetAliveBarbariansCount() == 1 &&
           g.GetAliveFreeCities() == Ids{3}, "living player categories");
    expect(ever == Ids{9, 5, 1, 2, 3, 4} && g.GetWasEverAlive() == ever &&
           g.GetWasEverAliveCount() == 6 && g.GetWasEverAliveMajorIDs() == Ids{9, 2} &&
           g.GetWasEverAliveMajors() == Ids{9, 2} && g.GetWasEverAliveMajorsCount() == 2 &&
           g.GetWasEverAliveMinors() == Ids{5, 4} && g.GetWasEverAliveMinorsCount() == 2,
           "historical lists include defeated players");
    expect(teams.size() == 1 && teams.at(GameCore::TeamTypes(11)) == GameCore::Player::List{&g.players[9], &g.players[2]} &&
           g.GetTeamPlayers(GameCore::TeamTypes(11)) == &teams.at(GameCore::TeamTypes(11)), "team maps include only historical majors");
    g.ClearLists();
    expect(teams.empty() && ever.empty() && alive.empty() && f.gameplay.calls == 0,
           "views follow clearing without consuming randomness");
}

void test_player_prefix() {
    Fixture f;
    f.slot(9);
    f.slot(5);
    f.config.slots[9].team = f.config.slots[5].team = 11;
    f.config.difficulties = {{0x12345678, 1}, {0xaabbccdd, 0}};
    constexpr Hash districts[]{0xfffffffeu, 0x5555};
    constexpr Hash projects[]{0x11223344};
    PlayerStream codec{f.config, {districts}, {projects}};
    std::stringstream enums;
    Id value;
    expect(codec.DifficultyHash(1) == 0x12345678 && codec.DifficultyHash(0x12345678) == 0x12345678 &&
           codec.DifficultyHash(2) == none && codec.DifficultyIndex(1) == 1 &&
           codec.DifficultyIndex(0xaabbccdd) == 0 && codec.DifficultyIndex(none) == -1,
           "dense indices and valid hashes use the same definitions");
    codec.WriteDifficulty(enums, 1);
    codec.WriteBlocking(enums, -4);
    expect(enums.str() == "\x78\x56\x34\x12\xfc\xff\xff\xff" &&
           codec.ReadDifficulty(enums, value) && value == 1 &&
           codec.ReadBlocking(enums, value) && value == -4, "hashed handicap and signed blocking type");
    auto& game = f.game;
    game.InitializePlayerManager();
    auto& nine = *game.ManagerInitializePlayer(9, 1);
    game.ManagerInitializePlayer(5, 0);
    game.InitializeAliveState(5, false);
    nine.location = {-3, 8};
    nine.score = -19;
    nine.modifiers = {-11, 2, 3, 4, 5, 6, {7, 8, 9}, 10, 11, 12, 13, 14};
    nine.move_capital_district = 1;
    nine.move_capital_project = 0;
    nine.circumnavigated = true;
    nine.military_combat_adjacency = true;
    auto& turn = game.turn_state(9);
    turn.active = turn.simultaneous = true;
    turn.blocking_state = -2;
    std::stringstream stream;
    game.WritePlayerManager(stream, [&](std::ostream& out, const GameCore::Player::Instance& player) {
        codec.WritePrefix(out, player);
        out.put('F'); // Synthetic stand-in for the remainder, starting with formations.
    });
    const auto bytes = stream.str();
    expect(bytes.size() == 8 + 2 * (4 + 98 + 1) && bytes[12] == 47 && bytes[16] == 9 &&
           bytes[12 + 24] == 3 && bytes[12 + 68] == 14 &&
           bytes.substr(12 + 76, 6) == std::string(6, '\1') &&
           bytes.substr(12 + 82, 12) == std::string("\x78\x56\x34\x12\x55\x55\0\0\x44\x33\x22\x11", 12),
           "current prefix length, modifier order, one-byte flags and three definition hashes");
    game.UninitializePlayerManager();
    game.InitializePlayerManager();
    Ids initialized;
    std::streampos prefix_start;
    codec.initialize_influence_map = [&](GameCore::Player::Instance& player) {
        expect(stream.tellg() == prefix_start && !game.turn_state(player.id).alive,
               "influence map initialized before reading the player header");
        initialized.push_back(player.id);
    };
    f.calls.clear();
    game.ReadPlayerManager(stream, [&](std::istream& in, GameCore::Player::Instance& player) {
        prefix_start = in.tellg();
        expect(codec.ReadPrefix(in, player) == 47 && in.get() == 'F' &&
               game.GetAliveIDs() == Ids{9} && game.GetWasEverAliveIDs() == initialized &&
               std::ranges::equal(*game.GetTeamPlayers(GameCore::TeamTypes(11)), initialized, {}, &GameCore::Player::Instance::GetID), "membership rebuilt before formations");
    });
    auto& restored = *game.GetPlayer(9);
    const auto& m = restored.modifiers;
    expect(initialized == Ids{9, 5} && game.GetFirstTurnActiveHuman() == 9 &&
           restored.location == PlotCoord{-3, 8} && restored.score == -19 &&
           m.tiles == -11 && m.pillage_district == 2 && m.pillage_improvement == 3 &&
           m.district_percent == 4 && m.project_percent == 5 && m.wonder_percent == 6 &&
           m.scenario_scores == std::array<Id, 3>{7, 8, 9} && m.levy_tokens == 10 &&
           m.golden_age_routes == 11 && m.foreign_continent_routes == 12 &&
           m.ignore_strategic_resource_levied == 13 && m.healing_from_dispersal == 14 &&
           turn.blocking_state == -2 && turn.simultaneous && restored.circumnavigated &&
           restored.military_combat_adjacency && restored.difficulty == 1 &&
           restored.move_capital_district == 1 && restored.move_capital_project == 0 &&
           game.GetPlayer(5)->move_capital_project == -1 && !f.saw(alive_configuration) &&
           !f.gameplay.calls, "live player, processor and historical team state from player prefixes");
}

void test_rejected_player_prefix() {
    Fixture f;
    f.slot(2);
    f.game.InitializePlayerManager();
    auto& player = *f.game.ManagerInitializePlayer(2, 3);
    f.gameplay.Initialize(71);
    f.map_random.Initialize(82);
    player.score = 12;
    player.modifiers.pillage_district = -6;
    f.game.ClearLists();
    PlayerStream codec{f.config};
    bool initialized = false;
    codec.initialize_influence_map = [&](GameCore::Player::Instance&) { initialized = true; };
    for (Id version : {3, 34, 46, 47, 48}) {
        initialized = false;
        std::stringstream in;
        MessageStream::Write(in, version);
        MessageStream::Write(in, version == 47 ? 1 : 2);
        bool rejected = false;
        try { codec.ReadPrefix(in, player); }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && in.tellg() == (version == 47 ? 8 : 4) && initialized &&
               player.score == 12 && player.modifiers.pillage_district == -6 &&
               player.ever_alive && f.game.GetWasEverAlive().empty(),
               "invalid header stops after influence initialization and before fields and lists");
    }
    expect(f.gameplay.seed == 71 && !f.gameplay.calls && f.map_random.seed == 82 && !f.map_random.calls,
           "rejected player prefixes draw no RNG");
}

void test_formation_stream() {
    using S = PlayerStream;
    GameCore::Pathfinder::ResultNode node{-77, 2, 0x300, -6, 0x1234}, restored;
    std::stringstream item;
    S::WriteNode(item, node);
    S::ReadNode(item, restored);
    expect(item.str().size() == 20 && item.str()[0] == 1 && item.str().substr(18) == "\x34\x12" &&
           restored.data1_q8 == -77 && restored.data2 == 2 && restored.flags == 0x300 &&
           restored.x == -6 && restored.y == 0x1234, "result node version, widths and signed fields");
    std::vector<GameCore::Pathfinder::ResultNode> path;
    std::stringstream nodes;
    S::WritePath(nodes, {node, {512, 4, 8, 20, 21}});
    S::ReadPath(nodes, path);
    expect(path.size() == 2 && path.front().x == -6 && path.back().data1_q8 == 512 &&
           nodes.str().size() == 44, "counted path preserves order");

    GameCore::Formation::Instance group({0x50000, 0x20001}), copy;
    group.id = 0x50000;
    group.owner = 3;
    group.location = {10, 2};
    group.domain = 2;
    group.remaining_q8 = 321;
    group.can_attack = group.can_capture = group.moved_into_zoc = true;
    group.cache.path = path;
    group.cache.location = {20, 21};
    std::stringstream formation;
    S::WriteFormation(formation, group);
    copy.evaluating = true;
    S::ReadFormation(formation, copy);
    expect(formation.str().size() == 100 &&
           formation.str().substr(28, 8) == std::string("\0\0\1\0\1\0\1\0", 8) &&
           copy.id == group.id && copy.owner == 3 && copy.location == group.location &&
           copy.remaining_q8 == 321 && copy.domain == 2 && copy.can_attack && copy.can_capture &&
           copy.moved_into_zoc && !copy.evaluating && copy.GetAutoArchive().GetID() == copy.GetComponentID().GetBits() &&
           copy.cache.path.size() == 2 && copy.cache.location == PlotCoord{20, 21} &&
           copy.members == group.members, "live formation, path cache and archive identity");

    GameCore::Player::Instance::Formations groups(3), loaded(3);
    *groups.CreateAt(group.id) = group;
    group.id = 0x20001;
    group.cache.ClearPathCache();
    group.members.resize(1);
    *groups.CreateAt(group.id) = group;
    groups.EditList().Generation() = 0x50000;
    groups.EditList().RestoreFreeIndices(std::vector<Hash>{4, 2, 3, 5, 6, 7});
    std::stringstream slots;
    S::WriteContainer(slots, groups);
    S::ReadContainer(slots, loaded);
    expect(slots.str().substr(0, 16) == std::string("\1\0\1\0\20\0\0\0\10\0\0\0\2\0\0\0", 16) &&
           (*loaded.Begin()).GetID() == 0x50000 && loaded.at(0x20001).cache.path.empty() &&
           loaded.EditList().NextID() == 0x60004 && loaded.GetList().NextFree(4) == 2,
           "slot order is independent of generation, restored free list reuses released slots first");
    std::stringstream manager;
    S::WriteFormations(manager, groups);
    S::ReadFormations(manager, loaded);
    std::stringstream rewritten;
    S::WriteFormations(rewritten, loaded);
    expect(manager.str() == rewritten.str() && manager.str().substr(4) == slots.str(),
           "formation manager preserves capacity, generations and linked free order");

    for (auto data : {slots.str().substr(0, slots.str().size() - 1), slots.str()}) {
        if (data.size() == slots.str().size()) data.back() = 1;
        std::istringstream input(data);
        bool rejected = false;
        try { S::ReadContainer(input, loaded); }
        catch (const std::runtime_error&) { rejected = true; }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && loaded.EditList().Generation() == 0x50000, "short or corrupt free list rejected");
    }
    const auto* retained = loaded.Find(0);
    const auto released = loaded.GetList().FreeIndices();
    for (Hash tag : {0u, 1u, 0x10000u, 0x10001u, 0x10002u}) {
        std::stringstream input;
        MessageStream::Write(input, tag);
        MessageStream::Write(input, 32);
        bool rejected = false;
        try { S::ReadContainer(input, loaded); }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && input.tellg() == (tag == 0x10001 ? 8 : 4) &&
               loaded.Find(0) == retained && loaded.size() == 2 && loaded.EditList().Generation() == 0x50000 &&
               loaded.GetList().FreeIndices() == released, "unsupported slot tag or width leaves roster intact");
    }
}

void test_formation_reload() {
    Fixture f;
    f.gameplay.Initialize(71);
    f.map_random.Initialize(82);
    GameCore::Player::Instance::Formations groups(4), saved(4);
    groups.EditList().Reserve(10);
    groups.EditList().Reserve(5);
    auto* existing = groups.CreateAt(0x10002);
    existing->id = 0x10002;
    existing->members = {111, 222};
    groups.EditList().Generation() = 0x10000;
    expect(groups.GetList().Capacity() == 16 && groups.CreateAt(0x30002) == existing &&
           groups.GetList().FirstFree() == 0 && groups.GetList().FreeIndices().back() == 15,
           "formation reserve and occupied AddAt");
    bool rejected = false;
    try { groups.EditList().Reserve(65537); } catch (const std::length_error&) { rejected = true; }
    expect(rejected && groups.GetList().Capacity() == 16, "invalid formation capacity rejected");
    auto* group = saved.CreateAt(0x50002);
    group->id = 0x50002;
    group->owner = 4;
    group->members = {333};
    saved.CreateAt(0x40009)->id = 0x40009;
    saved.EditList().Generation() = 0x50000;
    std::stringstream wire;
    PlayerStream::WriteContainer(wire, saved);
    PlayerStream::ReadContainer(wire, groups);
    expect(&groups.at(group->id) == existing && !groups.contains(0x10002) &&
           existing->members == group->members && groups.size() == 2 &&
           groups.GetList().FreeIndices() == saved.GetList().FreeIndices() && groups.EditList().Generation() == saved.EditList().Generation(),
           "same capacity rekeys a live formation and fills an empty slot");

    saved.Reset();
    expect(saved.empty() && saved.GetList().Capacity() == 16 && !saved.EditList().Generation() &&
           saved.GetList().FreeIndices().size() == 16 && !saved.GetList().FirstFree(), "Clear retains blocks");
    std::stringstream overlap;
    PlayerStream::WriteContainer(overlap, saved);
    rejected = false;
    try { PlayerStream::ReadContainer(overlap, groups); }
    catch (const std::invalid_argument&) { rejected = true; }
    expect(rejected && groups.Find(2) == existing, "saved free slots overlap live formations");

    saved.EditList().Destroy();
    expect(!saved.GetList().Capacity() && saved.empty() && saved.owner == 4, "Destroy releases blocks");
    saved.CreateAt(0x60001)->id = 0x60001;
    std::stringstream replacement;
    PlayerStream::WriteFormations(replacement, saved);
    PlayerStream::ReadFormations(replacement, groups);
    expect(groups.GetList().Capacity() == 8 && groups.size() == 1 && !groups.Find(2) &&
           groups.Find(1)->id == 0x60001 && groups.owner == 4, "changed capacity replaces roster");
    saved.EditList().Destroy();
    for (Hash slot = 0; slot < 8; ++slot) {
        auto& g = *saved.CreateAt(slot);
        g.id = 0x70000 | slot;
        g.owner = saved.owner;
    }
    saved.EditList().Generation() = 0xffff0000;
    std::stringstream full;
    PlayerStream::WriteContainer(full, saved);
    full.put('!');
    auto* retained = groups.Find(1);
    PlayerStream::ReadContainer(full, groups);
    expect(full.get() == '!' && groups.size() == 8 && groups.Find(1) == retained &&
           groups.GetList().FreeIndices().empty() && groups.EditList().Generation() == 0xffff0000,
           "full retained block has sentinel endpoints and no next links");
    for (std::size_t offset : {17u, 9u, 5u}) {
        auto bad = full.str();
        bad[bad.size() - offset] ^= 1;
        std::istringstream input(bad);
        rejected = false;
        try { PlayerStream::ReadContainer(input, groups); }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && groups.Find(1) == retained && groups.GetList().FreeIndices().empty(),
               "reject invalid generation or non-sentinel head and tail on a full block");
    }
    saved.EditList().Destroy();
    std::stringstream empty;
    PlayerStream::WriteContainer(empty, saved);
    PlayerStream::ReadContainer(empty, groups);
    expect(!groups.GetList().Capacity() && groups.empty() && !groups.EditList().Generation(), "empty container releases all blocks");
    expect(f.gameplay.seed == 71 && !f.gameplay.calls && f.map_random.seed == 82 && !f.map_random.calls,
           "formation reload draws no RNG");
}

void test_player_fields() {
    Fixture f;
    f.gameplay.Initialize(71);
    f.map_random.Initialize(82);
    constexpr Hash districts[]{0x11223344}, improvements[]{0x66554433, 0x44332211};
    constexpr Hash features[]{0x43210000}, huts[]{0x10001, 0x10002};
    PlayerStream codec{f.config, {districts}};
    codec.goodies = huts;
    codec.features = features;
    codec.improvements = improvements;
    std::stringstream fields;
    GameCore::Player::Instance::Chop chop{};
    GameCore::Player::Instance::Pillage pillage{};
    codec.WriteChop(fields, {0, true, -1, 5});
    codec.WritePillage(fields, {4, 1, 0, -20});
    codec.ReadChop(fields, chop);
    codec.ReadPillage(fields, pillage);
    expect(fields.str().size() == 29 && fields.str()[0] == 0 && fields.str()[4] == 1 &&
           fields.str().substr(17, 8) == "\x11\x22\x33\x44\x44\x33\x22\x11" &&
           chop.feature == 0 && chop.ban && chop.yield == -1 && chop.amount == 5 &&
           pillage.plunder == 4 && pillage.improvement == 1 && !pillage.district && pillage.amount == -20,
           "raw feature, plunder and yield, hashed improvement and district");
    std::stringstream input;
    PlayerRecords::Goodies counts;
    counts.push_back(9);
    counts.push_back(-2);
    codec.WriteGoodies(input, counts);
    GameCore::Player::Instance player;
    player.game = &f.game;
    GameCore::Player::Bonuses bonuses{player};
    bonuses.Reset(huts);
    bonuses.EditFlatBonuses()[0] = 42;
    codec.WriteBonuses(input, bonuses);
    player.era = 1;
    player.game_era = 2;
    codec.WriteEras(input, player);
    expect(input.str().size() == 60 && input.str()[0] == 1 && input.str()[24] == 4 &&
           input.str()[48] == 2, "component versions and hash array lengths");
    player.era = player.game_era = -1;
    constexpr Hash changed[]{0x10003, 0x10001};
    codec.goodies = changed;
    bonuses.Reset(changed);
    bonuses.EditFlatBonuses()[0] = 777;
    counts[0] = 3;
    counts[1] = 4;
    codec.ReadGoodies(input, counts);
    codec.ReadBonuses(input, bonuses);
    codec.ReadEras(input, player);
    expect(std::ranges::equal(counts, Ids{3, 9}) && bonuses.FlatBonuses()[0] == 0 && bonuses.FlatBonuses()[1] == 42 &&
           player.era == 1 && player.game_era == 2, "unknown hashes consumed and component defaults retained");
    for (Id version : {1, 2, 3, 5}) {
        std::stringstream bad;
        MessageStream::Write(bad, version);
        bool rejected = false;
        try { codec.ReadBonuses(bad, bonuses); }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && bad.tellg() == 4 && bonuses.FlatBonuses()[1] == 42,
               "unsupported bonus version stops before reset");
    }
    for (Id version : {1, 3}) {
        std::stringstream bad;
        MessageStream::Write(bad, version);
        bool rejected = false;
        try { codec.ReadEras(bad, player); }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && bad.tellg() == 4 && player.era == 1 && player.game_era == 2,
               "unsupported era version preserves both eras");
    }
    expect(f.gameplay.seed == 71 && !f.gameplay.calls && f.map_random.seed == 82 && !f.map_random.calls,
           "player component reads and rejections draw no RNG");
}

void test_movement_stream() {
    using namespace GameCore::AI;
    using namespace GameCore::Definition;
    using Globals = GameCore::Context::Globals;
    struct RestoreContext {
        decltype(Globals::ms_pkCurrentContext) previous = Globals::ms_pkCurrentContext;
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    Fixture f;
    f.slot(63, barbarian, 1);
    f.config.slots[63].SetAsAI();
    f.game.InitializePlayerManager();
    auto& player = *f.game.ManagerInitializePlayer(63, -1);
    Test::DefinitionContext live{f.game};
    live.context.m_pkDefinitions = std::make_unique<Repository>();
    auto& repo = *live.context.m_pkDefinitions;
    auto& moves = const_cast<AllowedMoveCollection&>(repo.GetAllowedMoveDefinitions());
    for (auto name : {"Move to Safety", "Explore Land", "Defend Camps"}) {
        auto move = std::make_unique<AllowedMove>();
        move->SetAllowedMoveType(name);
        move->SetCollectionIndex(moves.size());
        moves.push_back(std::move(move));
    }
    ValueManager values{};
    auto encode = [&](const auto& value) {
        std::ostringstream out;
        Serialization::OStream stream{out, values, {}};
        expect(&(stream << value) == &stream, "movement output stream identity");
        return out.str();
    };
    auto decode = [&](const std::string& bytes, auto& value) {
        std::istringstream in(bytes + "!");
        Serialization::IStream stream{in, values, {}};
        expect(&(stream >> value) == &stream && in.get() == '!', "movement input stream boundary");
    };
    auto reject = [&](const std::string& bytes, auto& value) {
        std::istringstream in(bytes);
        Serialization::IStream stream{in, values, {}};
        try { stream >> value; }
        catch (const std::invalid_argument&) { return; }
        catch (const std::runtime_error&) { return; }
        throw std::runtime_error("accepted invalid movement stream");
    };
    auto words = [](auto... fields) {
        std::ostringstream out;
        (MessageStream::Write(out, fields), ...);
        return out.str();
    };
    Move move;
    decode(words(2, MakeHash("Unknown"), -44), move);
    expect(move.GetType() == MoveType{-1} && encode(move) == words(2, UINT32_MAX, -44),
           "unknown allowed move becomes the missing hash");
    const auto defend = words(2, MakeHash("Defend Camps"), 419);
    const auto explore = words(2, MakeHash("Explore Land"), INT32_MIN);
    const auto list = words(1, 3, 426, INT32_MIN, 419, 3) + explore + defend + explore;
    MoveList loaded, copy;
    decode(list, loaded);
    copy = loaded;
    loaded.Update();
    expect(encode(copy) == list && copy.begin()[0].GetType() == MoveType{1} &&
           copy.begin()[1].GetType() == MoveType{2} && loaded.begin()[0].GetType() == MoveType{2},
           "deep copy preserves signed base moves, duplicate hashes and saved order until activation");
    reject(words(1, 2, 3), move);
    reject(words(2, 0, 0), loaded);
    reject(words(1, UINT32_MAX), loaded);
    reject(words(1, 0, UINT32_MAX), loaded);
    Control::Manager control;
    player.ai_control = &control;
    control.Initialize(&player);
    Control::Callbacks temporary;
    auto* controller = control.CreateController(&temporary);
    const auto id = controller->GetID();
    controller->callbacks = nullptr;
    controller->run_priority = Control::ControlPriority{2};
    controller->recruit_priority = Control::ControlPriority{4};
    NpcUnit unit;
    unit.controller = id;
    control.units.push_back(&unit);
    Homeland homeland;
    Tactical tactical;
    player.m_pkHomelandAI = &homeland;
    player.m_pkTacticalAI = &tactical;
    const auto saved = words(2, 63, id) + list + words(-284);
    auto& signals = player.GetSignals();
    reject(words(1, 63, id) + list + words(-1), tactical);
    reject(words(2, -1, id) + list + words(-1), tactical);
    reject(words(2, 63, id + 0x10000u) + list + words(-1), tactical);
    for (std::size_t cut = 0; cut < saved.size(); ++cut) reject(saved.substr(0, cut), tactical);
    expect(!controller->callbacks && control.update.empty() && control.finish.empty() &&
           signals.turn_activate.Empty() && signals.turn_deactivate.Empty() &&
           signals.do_turn.empty() && signals.turn_end.Empty() && unit.controller == id,
           "every short Tactical input rolls back the registration without dropping a unit");
    decode(saved, tactical);
    expect(encode(tactical) == words(2, 63, id) + list + words(-1) &&
           dynamic_cast<TacticalAiControlCallbacks*>(controller->callbacks) &&
           controller->run_priority == Control::ControlPriority{2} &&
           controller->recruit_priority == Control::ControlPriority{4} &&
           !tactical.IsInitialized() && tactical.boundTo(player) && unit.controller == id,
           "Tactical restores callbacks, preserves live assignments and resolves missing Zombie role");
    auto role = std::make_unique<UnitAiType>();
    role->SetAiType("UNITTYPE_ZOMBIE");
    role->SetCollectionIndex(0);
    const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions()).push_back(std::move(role));
    decode(saved, tactical);
    expect(encode(tactical) == words(2, 63, id) + list + words(0) && control.update.size() == 1 &&
           control.finish.size() == 1 && signals.do_turn.size() == 1 && !signals.turn_deactivate.Empty(),
           "repeated load resolves current Zombie definition and replaces all Tactical handles");
    signals.turn_activate.Emit(1, true);
    expect(tactical.priorities().begin()->GetType() == MoveType{2}, "activation rebuilds from base priorities");
    reject(words(1, 63, id, 3) + list, homeland);
    reject(words(2, 63, -1, 3) + list, homeland);
    const auto noController = words(1, 63, -1, -27) + list;
    decode(noController, homeland);
    expect(encode(homeland) == noController && control.controllers.size() == 1 &&
           control.update.size() == 2 && unit.controller == id,
           "Homeland restores additional priority and subscribes without allocating a controller");
    control.InitializePostLoad();
    const auto previous = std::get<Control::Manager::Listener>(control.listeners.at(0));
    control.InitializePostLoad();
    for (int priority = 4; priority >= 0; --priority) previous(priority, true, f.gameplay);
    expect(encode(homeland) == noController, "previous activation expires even with the same Homeland receiver");
    using Home = Simulation::UnitAiTurns<Homeland>;
    using Field = Simulation::UnitAiTurns<Tactical>;
    expect(control.listeners.size() == 2 && control.update.size() == 2 && control.finish.size() == 2 &&
           control.update[0].target<Home::Poll>() && control.update[1].target<Field::Poll>() &&
           control.finish[0].target<Home::Finish>() && control.finish[1].target<Field::Finish>(),
           "cached Homeland precedes Tactical even when Tactical loaded first");
    control.DoTurnActivate(true, f.gameplay);
    expect(homeland.priorities().begin()->GetType() == MoveType{2} && control.Find(id) == controller &&
           !control.Find(id + 0x10000u), "activation updates movement priorities and checks the full controller ID");
    auto old = control.update.front();
    tactical.Uninitialize();
    homeland.Uninitialize();
    expect(unit.controller == UINT32_MAX && control.controllers.empty() && control.update.empty() &&
           control.finish.empty() && control.listeners.empty() && signals.turn_activate.Empty() && signals.turn_deactivate.Empty() &&
           signals.do_turn.empty() && signals.turn_end.Empty() && old(1) && !f.gameplay.calls,
           "loaded receivers release assignments and subscriptions without consuming gameplay RNG");
}

void test_player_body() {
    using Part = PlayerPart;
    const std::vector<Part> common{
        Part::congress, Part::cities, Part::diplomacy, Part::districts, Part::names, Part::culture,
        Part::espionage, Part::religion, Part::resources, Part::stats, Part::techs, Part::treasury,
        Part::units, Part::trade, Part::great_people_points, Part::influence, Part::quests,
        Part::wmds, Part::improvements, Part::governors, Part::cultural_identity, Part::heroes
    };
    const std::vector<Part> participant{
        Part::control, Part::influence_map, Part::planning, Part::city_manager, Part::culture_ai,
        Part::diplomatic, Part::economic, Part::governors_ai, Part::grand_strategic, Part::homeland,
        Part::military, Part::research, Part::tactical, Part::targets, Part::behavior_trees
    };
    Fixture f;
    f.slot(5, Simulation::Religion::minor_level, 1);
    f.game.InitializePlayerManager();
    auto& p = *f.game.ManagerInitializePlayer(5, -1);
    constexpr Hash rows[]{0x11002334, 0x80004123};
    PlayerStream codec{f.config, {rows}, {rows}};
    codec.goodies = codec.units = codec.features = codec.continents = rows;
    codec.agendas = codec.promotion_classes = codec.improvements = codec.random_events = rows;
    GameCore::Player::Instance::Formations groups(5);
    PlayerRecords::Goodies goodies;
    GameCore::Player::Bonuses bonuses{p};
    bonuses.Reset(rows);
    PlayerRecords records{groups, goodies, bonuses};
    struct RestoreContext {
        GameCore::Context::Instance* context = GameCore::Context::Globals::ms_pkCurrentContext;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = context; }
    } restore;
    Test::DefinitionContext live{f.game};
    GameCore::AI::ValueManager values{};
    GameCore::AI::Control::Callbacks callbacks;
    GameCore::AI::Control::Manager manager;
    p.ai_control = &manager;
    manager.Initialize(&p);
    manager.CreateController(&callbacks)->SetRunPriority(GameCore::AI::Control::ControlPriority{3});
    records.control_definitions = records.movement_definitions = &values;
    live.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::AI::Homeland homeland;
    GameCore::AI::Tactical tactical;
    auto* home = manager.CreateController(&callbacks);
    auto* combat = manager.CreateController(&callbacks);
    home->callbacks = combat->callbacks = nullptr;
    const auto homeId = home->GetID(), combatId = combat->GetID();
    p.m_pkHomelandAI = &homeland;
    p.m_pkTacticalAI = &tactical;
    std::stringstream movement;
    for (auto word : {1u, 5u, homeId, 3u, 1u, 0u, 0u, 2u, 5u, combatId, 1u, 0u, 0u, UINT32_MAX})
        MessageStream::Write(movement, word);
    Serialization::IStream input{movement, values, {}};
    input >> homeland >> tactical;
    GameCore::AI::GrandStrategic strategic;
    p.grand_strategic_ai = &strategic;
    GameCore::AI::Diplomatic diplomatic;
    p.m_pkDiplomaticAi = &diplomatic;
    records.diplomatic_definitions = &values;
    diplomatic.Initialize(&p);
    diplomatic.TrackTradedFavor(37);
    records.strategic_definitions = &values;
    strategic.Initialize(&p);
    strategic.GetUnitProduction().Initialize(&p);
    strategic.victoryStrategy().Initialize(&p);
    Simulation::Regions::KnownRegions known;
    known.insert(0x81000123u);
    strategic.CreateTertiaryRegions(known);
    for (bool historical : {false, true}) {
        f.game.turn_state(5).alive = false;
        p.ever_alive = historical;
        p.era = 1;
        p.game_era = 2;
        p.score = -8;
        groups.Reset();
        auto* formation = groups.CreateAt(0x30002);
        formation->id = 0x30002;
        formation->owner = 5;
        formation->members = {0x60007};
        groups.EditList().Generation() = 0x30000;
        goodies.clear();
        goodies.push_back(8);
        goodies.push_back(9);
        bonuses.EditFlatBonuses()[1] = -11;
        p.encountered_units = {true, false};
        p.revealed_features = {false, true};
        p.found_continents = {true, true};
        p.agendas = {1, -1, 0};
        p.agenda_visibility = {4, -1, 2};
        p.foreign_continent_units.clear();
        p.SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes{0});
        p.SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes{rows[1]});
        p.SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes::NO_PROMOTION_CLASS);
        p.naval_districts.assign(1, GameCore::DistrictTypes{1});
        p.allowed_improvements = {0, -1};
        p.allowed_projects = {-28, 9};
        p.chop_behaviors = {{1, false, 2, 33}};
        p.additional_pillage = {{6, 1, 0, -5}};
        p.co2_reductions = {2, 3, 5, 7};
        p.hut_replacements = {1, -1};
        p.avoided_events = {1};
        p.terrain_work_impassable = {2, 3, 4};
        p.random_event_no_unit_damage = {9, -11};
        p.opposing_damage = {55, -3};
        p.properties[123].Set(512);
        auto expected = common;
        if (historical) expected.insert(expected.end(), participant.begin() + 1, participant.end());
        std::erase(expected, Part::diplomatic);
        std::erase(expected, Part::grand_strategic);
        std::erase(expected, Part::homeland);
        std::erase(expected, Part::tactical);
        expected.push_back(Part::properties);
        std::vector<Part> calls;
        std::size_t agenda_offset = 0;
        auto write = [&](Part part, std::ostream& out, const GameCore::Player::Instance& player) {
            calls.push_back(part);
            MessageStream::Write(out, part);
            if (part == Part::behavior_trees) agenda_offset = std::size_t(out.tellp());
            if (part == Part::properties) MessageStream::Write(out, player.properties.at(123).AsInt());
            return true;
        };
        std::stringstream archive;
        codec.WritePlayer(archive, p, records, write);
        expect(calls == expected, "writer follows native boundaries and ever-alive branch");
        const auto bytes = archive.str();
        archive.put('!');
        groups.Reset();
        goodies.clear();
        bonuses.EditFlatBonuses()[1] = 7;
        p.era = p.game_era = p.score = 0;
        p.ever_alive = !historical;
        p.encountered_units.clear();
        p.revealed_features.clear();
        p.found_continents.clear();
        p.agendas.clear();
        p.agenda_visibility.clear();
        p.foreign_continent_units.clear();
        p.naval_districts.clear();
        p.allowed_improvements.clear();
        p.allowed_projects.clear();
        p.chop_behaviors.clear();
        p.additional_pillage.clear();
        p.co2_reductions.fill(0);
        p.hut_replacements.clear();
        p.avoided_events.clear();
        p.terrain_work_impassable.clear();
        p.random_event_no_unit_damage.clear();
        p.opposing_damage.clear();
        p.properties.clear();
        f.calls.clear();
        calls.clear();
        Ids initialized;
        codec.initialize_agenda = [&](GameCore::Player::Instance& owner, Id agenda) {
            expect(&owner == &p && owner.agendas.size() == 3 && calls.back() == Part::behavior_trees,
                   "agenda callbacks see the full resized list after the last participant component");
            initialized.push_back(agenda);
        };
        auto consume = [&](Part part, std::istream& in, GameCore::Player::Instance& player) {
            calls.push_back(part);
            Part marker;
            MessageStream::Read(in, marker);
            expect(marker == part, "reader calls the right record");
            if (part == Part::properties) {
                Id value;
                MessageStream::Read(in, value);
                player.EditDynamicProperties()[123].Set(value);
            }
            return true;
        };
        bool influence = false;
        codec.initialize_influence_map = [&](GameCore::Player::Instance& owner) {
            expect(&owner == &p && archive.tellg() == 0 && calls.empty() && !influence,
                   "influence map setup is the first call even for nonparticipants");
            influence = true;
        };
        if (historical) {
            manager.controllers.Clear();
            diplomatic.Uninitialize();
            strategic.Uninitialize();
        }
        codec.ReadPlayer(archive, p, records, consume);
        expect(manager.Find(0x10000) && manager.Find(0x10000)->GetRecruitPriority() ==
               GameCore::AI::Control::ControlPriority{3}, "participant control restores the live recycled controller");
        expect(dynamic_cast<GameCore::AI::HomelandAiControlCallbacks*>(manager.Find(homeId)->callbacks) &&
               dynamic_cast<GameCore::AI::TacticalAiControlCallbacks*>(manager.Find(combatId)->callbacks) &&
               manager.controllers.size() == 3 && manager.update.size() == 2 && manager.finish.size() == 2,
               "Player v47 restores existing movement IDs without duplicate receivers");
        expect(diplomatic.GetPlayer() == &p && diplomatic.GetFavorTradedThisTurn() == 37,
               "v47 restores the live diplomatic component only for participants");
        expect(strategic.boundTo(p) && strategic.GetTertiaryRegions() == GameCore::IdList{0x81000123u},
               "participant reload restores the same strategic AI before movement");
        expect(influence, "missing influence map setup");
        codec.initialize_influence_map = {};
        expect(calls == expected && archive.get() == '!' && f.calls.back() == Call{listeners, 5} &&
               !f.gameplay.calls && groups.at(0x30002).members.at(0) == 0x60007 &&
               std::ranges::equal(goodies, Ids{8, 9}) && bonuses.FlatBonuses()[1] == -11 && p.score == -8 &&
               p.era == 1 && p.game_era == 2 && p.properties.at(123).AsInt() == 512 &&
               p.hut_replacements == Ids{1, -1} && p.avoided_events == Ids{1} &&
               p.terrain_work_impassable == Ids{2, 3, 4} && p.random_event_no_unit_damage == Ids{9, -11} &&
               p.opposing_damage == Ids{55, -3}, "current player body restores live fields and listeners");
        if (historical)
            expect(initialized == Ids{1, 0} && p.agendas == Ids{1, -1, 0} && p.agenda_visibility == Ids{4, -1, 2} &&
                   p.encountered_units[0] && p.revealed_features[1] && p.HasFoundAnyNewContinent() &&
                   p.foreign_continent_units.size() == 3 && p.foreign_continent_units[0] == UnitPromotionClassTypes{0} &&
                   p.foreign_continent_units[1] == UnitPromotionClassTypes{1} &&
                   p.foreign_continent_units[2] == UnitPromotionClassTypes::NO_PROMOTION_CLASS &&
                   p.naval_districts.size() == 1 && p.naval_districts[0] == GameCore::DistrictTypes{1} &&
                   p.allowed_improvements == Ids{0, -1} && p.allowed_projects == Ids{-28, 9} &&
                   p.chop_behaviors.at(0).amount == 33 && p.additional_pillage.at(0).amount == -5 &&
                   p.co2_reductions[3] == 7, "defeated participant keeps discovery and modifier state");
        else
            expect(initialized.empty() && p.agendas.empty() && p.allowed_projects.empty() &&
                   p.encountered_units.empty(), "never-alive slot skips participant state");
        std::ostringstream rewritten;
        codec.WritePlayer(rewritten, p, records, write);
        expect(rewritten.str() == bytes, "entire player record rewrites identically");

        p.agendas = {0, 1, 1, 0};
        initialized.clear();
        std::istringstream reused(bytes);
        codec.ReadPlayer(reused, p, records, consume);
        expect(reused.peek() == EOF && p.agendas == (historical ? Ids{1, 1, 0} : Ids{0, 1, 1, 0}) &&
               initialized == (historical ? Ids{1, 0} : Ids{}),
               "agenda resize retains sentinel slots and skips never-alive records");

        if (historical) {
            for (Id invalid : {-1, INT32_MAX}) {
                std::ostringstream count;
                MessageStream::Write(count, invalid);
                std::istringstream corrupt(bytes.substr(0, agenda_offset) + count.str());
                f.calls.clear();
                initialized.clear();
                bool failed = false;
                try { codec.ReadPlayer(corrupt, p, records, consume); }
                catch (const std::invalid_argument&) { failed = true; }
                expect(failed && initialized.empty() && !f.saw(listeners) && p.agendas == Ids{1, 1, 0},
                       "invalid agenda count stops before resize, agenda setup and listeners");
            }
        }
        AgendaRules agenda_rules;
        f.game.agenda_rules = &agenda_rules;
        agenda_rules.ai_instanced = agenda_rules.ai_initialized = true;
        agenda_rules.notify = [&](Part part, GameCore::Player::Instance& owner, Id agenda) {
            if (part == Part::city_manager && &owner == &p) initialized.push_back(agenda);
        };
        initialized.clear();
        codec.initialize_agenda = {};
        f.calls.clear();
        bool rejected = false;
        std::istringstream short_tail(bytes.substr(0, bytes.size() - 1));
        try { codec.ReadPlayer(short_tail, p, records, consume); }
        catch (const std::runtime_error&) { rejected = true; }
        expect(rejected && !f.saw(listeners), "no listener initialization on truncated player tail");
        expect(initialized == (historical ? Ids{1, 0} : Ids{}),
               "without stream override, live manager notifications precede the truncated tail");
        f.game.agenda_rules = nullptr;
        rejected = false;
        std::istringstream missing(bytes);
        try { codec.ReadPlayer(missing, p, records, {}); }
        catch (const std::logic_error&) { rejected = true; }
        expect(rejected && !f.saw(listeners), "missing reader stops at the external boundary");
        rejected = false;
        std::ostringstream unhandled;
        try {
            codec.WritePlayer(unhandled, p, records,
                [](Part, std::ostream&, const GameCore::Player::Instance&) { return false; });
        } catch (const std::logic_error&) { rejected = true; }
        expect(rejected, "unhandled writer cannot silently omit a component");
        auto unsupported = bytes;
        unsupported[0] = 46;
        std::istringstream old(unsupported);
        p.score = 123;
        calls.clear();
        rejected = false;
        try { codec.ReadPlayer(old, p, records, consume); }
        catch (const std::invalid_argument&) { rejected = true; }
        expect(rejected && old.tellg() == 4 && p.score == 123 && calls.empty() && !f.saw(listeners) &&
               !f.gameplay.calls && !f.map_random.calls, "unsupported player stops at version word");
        if (historical) {
            struct EmptyDatabase final : Database::IDatabaseConnection1 {
                void Destroy() override {
                    std::destroy_at(this);
                    ::operator delete(this);
                }
                Database::IDatabaseQuery1* Query(const char*, int) override { return nullptr; }
            };
            live.context.m_pGameplayDatabase = std::make_unique<EmptyDatabase>();
            GameCore::Game::Instance active;
            active.global_ai = &live.global_ai;
            auto* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
            // Control loads before Military, then the tree restores its operation ID.
            GameCore::AI::BehaviorTree::Manager trees;
            p.behavior_trees = &trees;
            trees.Initialize(&p);
            records.tree_definitions = &values;
            auto& tree = trees.install(0x20004, "Minor", 0, GameCore::AI::Control::ControlPriority{2});
            const auto controller = tree.GetControlId();
            GameCore::AI::Military military;
            p.military_ai = &military;
            military.Initialize(&p);
            records.military_definitions = &values;
            auto& op = military.install(0x40002, p);
            op.editTreeManagerId() = tree.GetTreeId();
            op.editTreeControlId() = controller;
            op.editTarget().Location = {2, 3};
            tree.AssignOperation(&op);
            std::stringstream body;
            codec.WritePlayer(body, p, records, [](Part part, std::ostream& out, const auto&) {
                MessageStream::Write(out, part);
                return part != Part::behavior_trees && part != Part::military;
            });
            body.put('!');
            trees.Uninitialize();
            GameCore::AI::BehaviorTree::Manager incoming;
            p.behavior_trees = &incoming;
            codec.ReadPlayer(body, p, records, [](Part part, std::istream& in, auto&) {
                Part seen;
                MessageStream::Read(in, seen);
                return seen == part && part != Part::behavior_trees && part != Part::military;
            });
            const auto* restored = incoming.FindById(0x20004);
            expect(body.get() == '!' && incoming.GetOwner() == &p && restored && restored->GetControlId() == controller &&
                   restored->GetOperation() && restored->GetOperation() == military.GetOperationForTree(controller) &&
                   military.IsActivelyTargeting({2, 3}) && restored->GetOperation()->GetControlId() == 0x40002 &&
                   manager.Find(controller) && manager.Find(controller)->IsValid() &&
                   &manager.Find(controller)->GetCallbacks().GetName() == &restored->GetTreeName() &&
                   !f.gameplay.calls && !f.map_random.calls,
                   "player v47 rebinds the military operation to the restored controller and behavior tree");
            military.Uninitialize();
            p.military_ai = nullptr;
            records.military_definitions = nullptr;
            incoming.Uninitialize();
            GameCore::Context::Globals::ms_pkCurrentGame = previous;
            p.behavior_trees = nullptr;
            records.tree_definitions = nullptr;
        }
    }
}

void test_player_stream() {
    std::stringstream ids;
    Id id = 0;
    expect(&WritePlayerID(ids, -2) == &ids && ids.str() == "\xfe\xff\xff\xff" &&
           &ReadPlayerID(ids, id) == &ids && id == -2, "signed player ID uses four bytes");

    Fixture source;
    auto& from = source.game;
    from.InitializePlayerManager();
    for (Id owner : {9, 5, 3}) {
        source.slot(owner);
        from.ManagerInitializePlayer(owner, -1);
    }
    from.InitializeAliveState(5, false);
    from.GetScratchPlayer(false);
    std::stringstream archive;
    Ids order;
    const auto write = [&](std::ostream& out, const GameCore::Player::Instance& player) {
        order.push_back(player.GetID());
        out.put(from.turn_state(player.GetID()).IsAlive() ? 'A' : 'D');
    };
    // One synthetic byte per delegated player body.
    const char expected[] = "\1\0\0\0\3\0\0\0\11\0\0\0A\5\0\0\0D\3\0\0\0A";
    expect(&from.WritePlayerManager(archive, write) == &archive &&
           archive.str() == std::string(expected, sizeof(expected) - 1) && order == Ids{9, 5, 3},
           "ordinary count includes eliminated players and excludes trailing scratch");
    archive.put('!');
    Fixture target;
    Components::Context parent;
    Components::Game components(parent, {});
    auto& manager = components.CreatePlayerManager();
    auto& game = target.game;
    game.components = &components;
    game.InitializePlayerManager();
    for (Id owner : order) {
        target.slot(owner);
        target.config.slots[owner].team = 11;
    }
    Ids started, read;
    game.player_lifecycle.initialize = [&](PlayerManagerKind kind, const PlayerParameters& params) {
        expect(params.serialization && params.alive && !params.candidate && !params.observer &&
               !params.scratch && params.difficulty == -1, "load starts from default parameters");
        if (kind == PlayerManagerKind::resources) started.push_back(params.id);
    };
    auto body = [&](std::istream& in, GameCore::Player::Instance& player) {
        read.push_back(player.GetID());
        expect(player.IsInitialized() && player.game == &game && game.EditValidPlayer(player.id) == &player &&
               game.GetWasEverAlive() == read && started == read && manager.allocated == read.size() &&
               !target.saw(alive_configuration) && target.calls.back() == Call{player_report, player.id},
               "instance and manager entries are live before the player body");
        game.turn_state(player.id).alive = in.get() == 'A';
        game.InitializeLists(); // Inside the delegated player reader, before formations.
    };
    expect(&game.ReadPlayerManager(archive, body) == &archive && archive.get() == '!' &&
           read == order && game.allocation == order && game.GetAlive() == Ids{9, 3} &&
           game.processor.alive_order == Ids{9, 3} && std::ranges::equal(*game.GetTeamPlayers(GameCore::TeamTypes(11)), order, {}, &GameCore::Player::Instance::GetID) &&
           !game.GetPlayer(64) && !target.gameplay.calls, "restored live and historical rosters");
    from.UninitializePlayer(5);
    std::stringstream sparse;
    bool rejected = false;
    try { from.WritePlayerManager(sparse, write); }
    catch (const std::logic_error&) { rejected = true; }
    expect(rejected && sparse.str().size() == 13, "reject a missing allocation after writing the prefix");
    from.UninitializePlayerManager();
    from.InitializePlayerManager();
    from.GetScratchPlayer(false);
    from.ManagerInitializePlayer(3, 0);
    from.ManagerInitializePlayer(5, 0);
    order.clear();
    std::stringstream scratch_first;
    from.WritePlayerManager(scratch_first, write);
    expect(order == Ids{64, 3}, "writer follows the physical prefix even with scratch first");
}

void test_player_stream_boundaries() {
    Fixture f;
    auto& game = f.game;
    game.InitializePlayerManager();
    f.slot(7);
    std::stringstream empty;
    game.WritePlayerManager(empty, {});
    expect(empty.str() == std::string("\1\0\0\0\0\0\0\0", 8), "empty manager header");
    game.ReadPlayerManager(empty, {});
    expect(game.allocation.empty(), "empty manager has no bodies");
    std::stringstream repeated(std::string("\7\0\0\0\2\0\0\0\7\0\0\0\7\0\0\0", 16));
    Ids owners;
    game.ReadPlayerManager(repeated, [&](std::istream&, GameCore::Player::Instance& p) { owners.push_back(p.id); });
    expect(game.PlayerCount() == 1 && owners == Ids{7, 7} && game.allocation == Ids{7},
           "version ignored and a repeated player reuses the same allocation");
    std::stringstream short_input(std::string("\1\0\0\0\1\0\0\0\5", 9));
    bool failed = false;
    try { game.ReadPlayerManager(short_input, {}); }
    catch (const std::runtime_error&) { failed = true; }
    expect(failed && !game.PlayerCount() && game.GetPlayer(7) && !game.GetPlayer(5),
           "reader resets count before first ID without clearing existing storage");
    std::stringstream bad_id(std::string("\1\0\0\0\1\0\0\0A\0\0\0", 12));
    failed = false;
    try { game.ReadPlayerManager(bad_id, {}); }
    catch (const std::out_of_range&) { failed = true; }
    expect(failed && game.allocation == Ids{7}, "out-of-range manager ID rejected before allocation");
    std::stringstream wrong_owner(std::string("/\0\0\0\5\0\0\0", 8));
    failed = false;
    try { PlayerStream{f.config}.ReadPrefix(wrong_owner, *game.GetPlayer(7)); }
    catch (const std::invalid_argument&) { failed = true; }
    expect(failed && game.GetPlayer(7)->id == 7, "inconsistent inner ID rejected before restoring flags");
}

void test_loaded_player_views() {
    Fixture f;
    auto& game = f.game;
    game.InitializePlayerManager();
    expect(!game.EditValidPlayer(-1) && !game.EditValidPlayer(65) && !game.EditValidPlayer(12) &&
           !game.ManagerEditPlayer(12) && game.GetFirstTurnActiveHuman() == -1, "unallocated players");
    f.slot(3, 0x7788);
    f.slot(5, major, 1);
    f.slot(9);
    f.slot(2);
    for (Id id : {3, 5, 9, 2}) {
        auto* player = game.ManagerInitializePlayer(id, -1);
        expect(game.ManagerEditPlayer(id) == player && game.EditValidPlayer(id) == player,
               "both manager views address the same player");
        game.turn_state(id).active = true;
    }
    auto* scratch = game.GetScratchPlayer(false);
    expect(game.EditValidPlayer(64) == scratch && game.ManagerEditPlayer(64) == scratch &&
           game.GetFirstTurnActiveHuman() == 9, "first human in alive major order");
    game.turn_state(9).active = false;
    expect(game.GetFirstTurnActiveHuman() == 2, "inactive human skipped");
    game.UninitializePlayer(2);
    expect(!game.EditValidPlayer(2) && game.GetFirstTurnActiveHuman() == -1,
           "no remaining active human major");
}

void test_player_tables() {
    Fixture f;
    auto& g = f.game;
    g.InitializePlayerManager();
    const Id* index = g.GetPlayerToIndex();
    const Id* ids = g.GetPlayerToID();
    for (Id id = 0; id <= 64; ++id)
        expect(index[id] == -1 && ids[id] == -1, "initial allocation table sentinels");
    f.slot(52);
    f.slot(3);
    f.slot(0);
    f.observe = [&](Step step) {
        if (step == create_player_components && f.calls.back().first == 52)
            expect(index[52] == 0 && ids[52] == 52, "tables precede component attachment");
    };
    g.ManagerInitializePlayer(52, 1);
    g.GetScratchPlayer(false);
    g.ManagerInitializePlayer(3, 1);
    expect(index[64] == 1 && ids[64] == 64 && index[3] == 2 && ids[3] == 3 &&
           index[2] == -1 && ids[2] == -1, "player ID keys include scratch");
    g.InitializeAliveState(52, false);
    g.ClearLists();
    expect(index[52] == 0 && ids[52] == 52, "allocation survives defeat and list clearing");
    g.ReleaseScratchPlayer();
    g.ManagerInitializePlayer(0, 1);
    expect(index[64] == -1 && ids[64] == -1 && index[0] == 1 && ids[0] == 0 &&
           index[3] == 2 && g.GetPlayerToIndex() == index && g.GetPlayerToID() == ids,
           "slot reuse keeps both tables and other entries stable");
    g.UninitializePlayerManager();
    for (Id id = 0; id <= 64; ++id)
        expect(index[id] == -1 && ids[id] == -1, "teardown clears borrowed tables");
}

void test_archived_roster() {
    // camp-clear-inputs-1, allocation and slot data from before-runtime.
    Fixture f;
    f.slot(0);
    f.slot(1);
    f.slot(62, free_cities, 1);
    f.slot(63, barbarian, 1);
    auto& g = f.game;
    g.InitializePlayerManager();
    g.InitializePlayers();
    // before-combat-players gives the two cached sequences. before-metadata
    // gives each occupied slot's manager index.
    expect(g.GetAliveMajorIDs() == Ids{0, 1} && g.GetWasEverAlive() == Ids{0, 1, 62, 63},
           "archived alive majors and historical order");
    const auto* slots = g.GetPlayerToIndex();
    expect(slots[0] == 0 && slots[1] == 1 && slots[62] == 2 && slots[63] == 3 &&
           f.gameplay.calls == 0, "archived owner mappings and no setup draws");
}

void test_player_startup() {
    Fixture f;
    GameCore::Player::Instance p;
    p.id = 11;
    p.initialized = true;
    p.difficulty = 9;
    p.InitializeListeners(f);
    p.InitializeCivilization();
    expect(f.calls == Calls{{listeners, 11}} && p.initialized && p.difficulty == 9 &&
           p.GetID() == 11 && f.gameplay.calls == 0, "listener dispatch and empty civilization body");
}

void test_scratch_player() {
    Fixture f;
    auto& g = f.game;
    const auto& read = g;
    f.config.game_mode = 0xe9685ee7;
    f.local = 64;
    expect(!g.GetScratchPlayer(false), "inactive manager");
    g.InitializePlayerManager();
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == -1, "unallocated scratch excluded");
    auto& fallback = f.config.fallback;
    fallback.SetAsHuman();
    fallback.level = major;
    fallback.team = 19;
    auto* scratch = g.GetScratchPlayer(false);
    expect(scratch && scratch == read.GetPlayer(64) && scratch->IsScratch() &&
           !scratch->WasEverAlive() && !g.scratch_turn.IsAlive() && scratch->difficulty == -1 &&
           g.GetAlive().empty() && g.IsMajor(64) && g.IsHuman(64) && g.GetTeam(64) == 19 &&
           f.calls == Calls{{create_player_components, 64}, {player_instance_managers, 64},
                            {visibility_player, 64}, {player_report, 64}}, "scratch skips alive state");
    fallback.level = free_cities;
    expect(g.IsFreeCities(64) && !g.IsMajor(64), "live scratch level");
    fallback.level = barbarian;
    expect(g.IsBarbarian(64) && !g.IsFreeCities(64), "scratch barbarian");
    fallback.level = 0xc2577075;
    expect(g.IsMinor(64) && !g.IsBarbarian(64), "scratch minor");
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == 64 && g.local_observer == 64, "engine can select allocated scratch");
    f.calls.clear();
    expect(g.GetScratchPlayer(false) == scratch && f.calls.empty() &&
           g.GetScratchPlayer(true) == scratch &&
           f.calls == Calls{{visibility_player, 64}, {player_report, 64}}, "forced refresh");
    f.calls.clear();
    g.ReleaseScratchPlayer();
    g.ReleaseScratchPlayer();
    expect(!read.GetPlayer(64) && !g.IsHuman(64) && g.allocation == Ids{-1} &&
           f.calls == Calls{{uninitialize_player, 64}, {player_removed, 64}}, "release once");
}

void test_player_removal() {
    Fixture f;
    auto& g = f.game;
    g.InitializePlayerManager();
    for (Id id : {5, 3, 2}) {
        f.slot(id);
        g.ManagerInitializePlayer(id, id);
    }
    f.calls.clear();
    g.DeallocateInstance(-1, g.GetPlayer(5));
    g.DeallocateInstance(5, nullptr);
    g.UninitializePlayer(-1);
    g.UninitializePlayer(6);
    expect(g.GetPlayer(5) && f.calls.empty(), "rejected removal does not notify");
    f.observe = [&](Step step) {
        if (step == uninitialize_player)
            expect(g.GetPlayer(3) && g.GetAlive() == Ids{5, 3, 2}, "teardown before deallocation");
        if (step == player_removed)
            expect(!g.GetPlayer(3) && g.GetAlive() == Ids{5, 2}, "removal report after rebuild");
    };
    g.UninitializePlayer(3);
    expect(g.allocation == Ids{5, -1, 2} &&
           f.calls == Calls{{uninitialize_player, 3}, {player_removed, 3}}, "preserve physical hole");
    f.observe = {};
    g.DeallocateInstance(5, g.GetPlayer(5));
    expect(!g.GetPlayer(5) && g.GetAlive() == Ids{5, 2}, "raw deallocation leaves lists alone");
    g.ManagerInitializePlayer(3, 11);
    expect(g.allocation == Ids{3, -1, 2} && g.GetAliveMajors() == Ids{3, 2} &&
           g.GetPlayer(3)->difficulty == 11, "reuse earliest free slot with new state");
    f.calls.clear();
    g.SetLocalPlayer(2);
    f.observe = [&](Step step) {
        expect(!g.IsPlayerManagerInitialized() && step == uninitialize_player &&
               g.GetAlive() == Ids{3, 2}, "teardown guard precedes cleanup");
    };
    g.UninitializePlayerManager();
    g.UninitializePlayerManager();
    expect(g.GetAlive().empty() && g.allocation.empty() && !g.GetPlayer(3) &&
           f.turn.local_player == -1 && g.local_observer == -1 &&
           f.calls == Calls{{uninitialize_player, 3}, {uninitialize_player, 2}},
           "ordered teardown skips holes and clears once");
    expect(g.InitializePlayerManager() && !g.GetPlayer(2) && !g.GetPlayer(64), "fresh manager");
    f.observe = {};
    g.GetScratchPlayer(false);
    for (Id id = 0; id < 64; ++id) g.ManagerInitializePlayer(id, 0);
    expect(g.GetPlayer(63) && g.allocation.size() == 65 && g.GetAlive().size() == 63 &&
           g.GetAlive().back() == 62, "list scan stops after 64 physical slots");
}

void test_slots() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.config;
    for (Id status = -1; status <= 6; ++status) {
        const GameCore::Configuration::Player::Instance slot{status};
        expect(slot.IsParticipant() == (status == 1 || status == 3) &&
               slot.IsHuman() == (status == 3) && !slot.IsMajor(), "slot status");
    }
    f.slot(5);
    expect(c.slots[5].IsMajor(), "major level");
    expect(!g.ManagerInitializePlayer(5, 1) && f.calls.empty(), "inactive manager");
    expect(g.InitializePlayerManager(), "manager ready");
    auto* first = g.AllocateInstance(5);
    expect(first == g.AllocateInstance(5) && g.allocation == Ids{5} &&
           f.calls == Calls{{create_player_components, 5}}, "unique allocation");
    g.InitializeAliveState(5, false);
    expect(!c.slots[5].alive && !f.turn.players[5].alive && f.saw(alive_configuration), "dead state");
    expect(g.InitializePlayerInstance(5, 2) && g.InitializePlayerInstance(5, 3) &&
           first->ever_alive && first->difficulty == 2 && c.slots[5].alive && f.turn.players[5].human,
           "initialize once");
    expect(g.InitializePlayerManager() && g.allocation == Ids{5}, "manager guard");
    f.slot(1, free_cities, 1);
    f.slot(2, barbarian, 1);
    f.slot(4, 0x7788, 1);
    f.slot(3);
    c.slots[3].team = c.slots[5].team = 8;
    for (Id id : {1, 2, 4, 3}) expect(g.ManagerInitializePlayer(id, 7), "allocate");
    g.InitializeAliveState(3, false);
    g.InitializeLists();
    expect(g.processor.alive_order == g.lists.alive && g.lists.alive == Ids{5, 1, 2, 4} && g.lists.majors == Ids{5} &&
           g.lists.free == Ids{1} && g.lists.barbarians == Ids{2} && g.lists.minors == Ids{4} &&
           g.lists.ever_alive == g.allocation && g.lists.ever_minors == Ids{4} &&
           g.lists.ever_majors == Ids{5, 3} && g.lists.teams.at(GameCore::TeamTypes(8)) == GameCore::Player::List{&g.players[5], &g.players[3]}, "allocation order");
    g.SetLocalPlayer(-1);
    expect(g.local_observer == 1000 && f.turn.local_player == -1, "observer fallback");
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == 5 && g.local_observer == 5, "first alive human");
    g.InitializeAliveState(3, true);
    g.InitializeLists();
    f.turn.players[3].active = true;
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == 3, "active human preferred");
    c.slots[5].status = c.slots[3].status = 1;
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == 1000, "hotseat without human");
    expect(c.IsHotseat() && c.IsAnyMultiplayer(), "hotseat game mode");
    c.game_mode = 0;
    expect(!c.IsHotseat() && c.IsAnyMultiplayer(), "other game modes");
    c.game_mode = 0xe9685ee7;
    expect(!c.IsHotseat() && !c.IsAnyMultiplayer(), "single player");
    f.local = 2;
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == 2, "engine local player");
    f.local = 12;
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == -1, "invalid local player");
    c.world_builder = true;
    f.local = 5;
    g.InitializeLocalPlayer();
    expect(f.turn.local_player == -1 && g.local_observer == 1000, "builder observer");
}

void test_players() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.config;
    g.InitializePlayerManager();
    f.slot(2);
    auto& slot = c.slots[2];
    slot.status = 5;
    g.InitializePlayer(2);
    slot.status = 3;
    for (Hash absent : {none, 0u}) {
        slot.civilization = absent;
        g.InitializePlayer(2);
        slot.civilization = 0x2222;
        slot.leader = absent;
        g.InitializePlayer(2);
    }
    expect(f.calls.empty(), "invalid major rejected");
    slot.level = barbarian;
    slot.era = 0;
    c.handicap = 0x3333;
    c.difficulties = {{0x3333, 0}, {0x4444, 1}};
    g.InitializePlayer(2);
    expect(g.players[2].difficulty == 0 && g.players[2].era == 0 &&
           f.calls == Calls{{create_player_components, 2}, {alive_configuration, 2},
           {player_instance_managers, 2}, {visibility_player, 2}, {player_report, 2},
           {listeners, 2}, {player_era_signal, 2, 0}, {game_era_signal, 2, -1},
           {player_era_report, 2, 0}, {player_ai, 2}, {barbarian_player, 2}},
           "minor without leader and game fallbacks");
    f.slot(1, free_cities, 1);
    c.slots[1].handicap = 0x4444;
    c.slots[1].era = medieval;
    f.slot(3);
    f.slot(4);
    c.slots[4].leader = none;
    f.calls.clear();
    g.InitializePlayers();
    expect(f.saw(free_cities_player) && g.players[1].difficulty == 1 && g.players[1].era == 2 &&
           g.lists.alive == Ids{2, 1, 3}, "slot overrides");
    expect(Calls(f.calls.end() - 4, f.calls.end()) == Calls{{wait_ai_jobs}, {player_signal, 1},
           {player_signal, 2}, {player_signal, 3}}, "signals use configuration order");
    f.calls.clear();
    g.players[1].city_order = {17, 3};
    g.SetEra(1, medieval);
    expect(f.calls.empty(), "same era is silent");
    g.SetStartingEra(1, 1);
    expect(g.players[1].era == 1 && f.calls == Calls{{player_era_signal, 1, 1},
           {game_era_signal, 1, 2}, {city_era_report, 1, 17}, {city_era_report, 1, 3},
           {player_era_report, 1, 1}}, "era and city order");
    g.game_attached = false;
    f.calls.clear();
    g.SetStartingEra(1, 0xf123);
    expect(g.players[1].era == -1 && !f.saw(game_era_signal), "unknown era");
    c.world_builder = true;
    c.difficulties.clear();
    f.slot(7, free_cities);
    g.InitializePlayer(7);
    expect(!f.saw(free_cities_player) && g.players[7].difficulty == -1, "builder and no difficulty");
}

struct AgendaFixture : Fixture {
    AgendaRules rules;

    AgendaFixture() {
        rules.agendas.resize(8);
        for (Id i = 0; i < 8; ++i) {
            rules.agendas[i].random_rows.push_back(i);
            rules.random_rows.push_back({i});
        }
        rules.tags = {{0, 1, 2}, {3}};
        game.agenda_rules = &rules;
        game.InitializePlayerManager();
        slot(4);
        slot(5);
        config.slots[5].leader = 0x1112;
        game.InitializePlayers();
        calls.clear();
    }
};

void test_agenda_insertion() {
    AgendaFixture f;
    auto& p = f.game.players[4];
    auto& rules = f.rules;
    using enum PlayerPart;
    std::vector<PlayerPart> parts;
    rules.notify = [&](PlayerPart part, GameCore::Player::Instance& owner, Id agenda) {
        expect(&owner == &p && agenda == 7, "forward agenda to each manager for the same player");
        parts.push_back(part);
    };
    p.InitializeAgenda(7);
    rules.ai_instanced = true;
    p.InitializeAgenda(7);
    expect(parts.empty(), "absent and uninitialized AI skip agenda forwarding");
    rules.ai_initialized = true;
    p.InitializeAgenda(7);
    const std::vector<PlayerPart> expected{city_manager, culture_ai, diplomatic, economic,
        grand_strategic, homeland, military, research, tactical, behavior_trees};
    expect(parts == expected && p.agendas.empty(), "initialization alone only forwards the agenda");
    parts.clear();
    Ids effects;
    rules.report = [&](Hash type, Id player, Id agenda) {
        expect(type == 0x7124e66b && player == 4 && parts == expected,
               "player report follows manager notifications");
        effects.push_back(agenda);
    };
    f.game.GetSignals().player_agenda_added.Subscribe([&](const GameCore::Player::Instance* owner, Id agenda, Id visibility) {
        expect(owner == &p && effects.back() == agenda && p.GetVisibilityForAgenda(agenda) == visibility,
               "signal follows the report and sees the committed pair");
        effects.push_back(visibility);
    });
    f.game.InitializePlayerHistoricalAgendas();
    expect(effects == Ids{7, 0} && !f.saw(historical_agenda), "historical installation with zero visibility");
    rules.agendas[7].first_exclusions = {-1, 1};
    rules.agendas[7].second_exclusions = {2};
    expect(!p.IsAgendaAllowed(1) && !p.IsAgendaAllowed(2) && p.IsAgendaAllowed(-1) &&
           p.IsAgendaAllowed(7), "both exclusion lists, null references and duplicate separate from eligibility");
    expect(!p.AddAgenda(7, 5) && !p.AddAgenda(2, 8) && effects == Ids{7, 0} &&
           p.agenda_visibility == Ids{0}, "duplicate and exclusion reject without effects");
    parts.clear();
    p.agendas = {-1, 7};
    p.agenda_visibility = {-1, 0};
    expect(!p.AddAgenda(1, 5) && !p.AddAgenda(-1, 3) && p.AddAgenda(7, 6) &&
           p.agendas == Ids{7, 7} && p.agenda_visibility == Ids{6, 0} &&
           effects == Ids{7, 0, 7, 6} && !f.gameplay.calls,
           "exclusions cross gaps but insertion stops at the first gap before a later duplicate");
}

void test_random_agendas() {
    AgendaFixture f;
    auto& g = f.game;
    auto& p = g.players[4];
    auto& q = g.players[5];
    f.config.world_builder = true;
    g.InitializePlayerRandomAgendas(1, {0}, 1, -1);
    f.config.world_builder = false;
    g.InitializePlayerRandomAgendas(0, {0}, 1, -1);
    g.InitializePlayerRandomAgendas(1, {0}, 1, 6);
    g.InitializePlayerRandomAgendas(1, {}, 1, -1);
    expect(!f.gameplay.calls && p.agendas.empty() && q.agendas.empty(), "guards and empty pools preserve RNG");

    q.agendas = {0, -1, 1, 1};
    q.agenda_visibility = {0, -1, 0, 0};
    g.InitializeAliveState(5, false);
    g.InitializeLists();
    f.rules.random_rows[0].game_limit = 1;
    f.rules.random_rows[2].requires_religion = true;
    f.config.start_eras[0].obsolete_religion = true;
    g.InitializePlayerRandomAgendas(1, {0}, 2, -1);
    expect(!f.gameplay.calls, "dead majors count toward explicit and implicit limits before religion filtering");
    f.rules.random_rows[3].game_limit = 1;
    f.config.random_agendas = {{0, 3, {0, 1}, 4}};
    g.InitializePlayerRandomAgendas();
    expect(p.agendas == Ids{3} && p.agenda_visibility == Ids{4} && f.agendas.empty() &&
           f.gameplay.calls == 1 && f.gameplay.seed == 12345 && !f.map_random.calls,
           "era setup draws once for the sole eligible agenda then exhausts the pool");
    f.config.start_eras[0].obsolete_religion = false;
    g.GetSignals().agendas = {{6, 1, {0}, 7}};
    g.GetSignals().civic_culturevated.Emit(4, 6);
    expect(p.agendas == Ids{3, 2} && p.agenda_visibility == Ids{4, 7} && f.gameplay.calls == 2,
           "civic uses the same live roster and agenda rules");
}

void test_agenda_draws() {
    {
        AgendaFixture f;
        f.gameplay.Initialize(1234);
        auto& p = f.game.players[4];
        p.agendas = {7};
        p.agenda_visibility = {1};
        f.rules.agendas[7].second_exclusions = {0};
        f.rules.tags[0] = {0, 1};
        f.game.InitializePlayerRandomAgendas(1, {0}, 4, 4);
        expect(p.agendas == Ids{7, 1} && f.gameplay.calls == 5 && f.gameplay.seed == 3709390079u &&
               f.game.players[5].agendas.empty(), "four excluded draws followed by fifth pick for requested player");
    }
    {
        AgendaFixture f;
        auto& p = f.game.players[4];
        p.agendas = {7};
        p.agenda_visibility = {1};
        f.rules.agendas[7].first_exclusions = {0, 1};
        f.rules.tags[0] = {0, 1};
        f.rules.random_rows[1].agenda = 2;
        f.rules.random_rows[1].game_limit = 1;
        f.rules.agendas[1].random_rows.clear();
        f.rules.agendas[2].random_rows = {1, 2};
        f.game.InitializePlayerRandomAgendas(1, {0}, 4, -1);
        expect(p.agendas == Ids{7, 2} && f.game.players[5].agendas == Ids{1} &&
               f.gameplay.calls == 6 && f.gameplay.seed == 3256818826u,
               "fifth rejection scans random rows, masks original pick at fallback limit and continues");
    }
    {
        AgendaFixture f;
        f.gameplay.Initialize(2);
        f.rules.preferred_by_leader[0] = {{-1, 100}, {4, 90}, {0, 65}};
        f.game.InitializePlayerRandomAgendas(1, {0}, 2, -1);
        expect(f.game.players[4].agendas == Ids{0} && f.game.players[5].agendas == Ids{1} &&
               f.gameplay.calls == 2 && f.gameplay.seed == 1495354192u,
               "65 percent replaces first weight by floor(130/35) then restores for the second leader");
    }
    {
        AgendaFixture f;
        f.gameplay.Initialize(2);
        f.rules.tags[0] = {0, 1, 2, 3, 4, 5, 6};
        f.rules.preferred_by_leader[0] = {{0, 60}};
        Ids seen;
        f.rules.preference = [&](const GameCore::Player::Instance& p, Id agenda) {
            expect(p.GetID() == 4, "preferences for selected player only");
            seen.push_back(agenda);
            return agenda == 0 ? 2 : -1;
        };
        f.game.InitializePlayerRandomAgendas(1, {0}, 2, 4);
        expect(f.game.players[4].agendas == Ids{0} &&
               seen == Ids{0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5, 6},
               "positive supplied preference adds to the saved leader weight on the second pass");
    }
    {
        AgendaFixture f;
        f.gameplay.Initialize(123);
        f.rules.preferred_by_leader[0] = {{0, 65}};
        f.game.InitializePlayerRandomAgendas(1, {0}, 2, 4);
        expect(f.game.players[4].agendas == Ids{1} && f.gameplay.calls == 1,
               "draw just above three fifths observes Q8 truncation of the preferred weight");
    }
    {
        AgendaFixture f;
        f.gameplay.Initialize(2);
        f.rules.tags[0] = {0, 1};
        f.rules.tags[1] = {0};
        f.game.InitializePlayerRandomAgendas(1, {1, 0}, 3, 5);
        expect(f.game.players[5].agendas == Ids{0} && f.game.players[4].agendas.empty(),
               "shared tag references repeat in traversal order");
    }
    {
        AgendaFixture f;
        f.rules.preferred_by_leader[0] = {{0, 100}};
        f.rules.random_rows[0].game_limit = 1;
        f.game.InitializePlayerRandomAgendas(2, {0}, 5, -1);
        expect(f.game.players[4].agendas == Ids{0, 1} && f.gameplay.calls == 2,
               "guaranteed vector survives a limit while duplicate fallback scans the ordinary pool");
    }
    {
        AgendaFixture f;
        f.rules.preferred_by_leader[0] = {{1, 80}};
        f.rules.preference = [](const GameCore::Player::Instance&, Id agenda) { return agenda == 2 ? 20 : 0; };
        f.rules.random_rows[1].game_limit = 1;
        f.game.InitializePlayerRandomAgendas(2, {0}, 5, -1);
        expect(f.game.players[4].agendas == Ids{1, 2} && f.game.players[5].agendas.empty() &&
               f.gameplay.calls == 2 && f.gameplay.seed == 3554416254u,
               "100 percent uses the preferred pool and returns before later players");
    }
    {
        AgendaFixture f;
        f.rules.random_rows[0].agenda = 2;
        f.rules.preferred_by_leader[0] = {{0, 100}};
        auto& p = f.game.players[4];
        p.agendas = {7};
        p.agenda_visibility = {1};
        f.rules.agendas[7].second_exclusions = {0};
        f.game.InitializePlayerRandomAgendas(1, {0}, 5, -1);
        expect(p.agendas == Ids{7, 2} && f.gameplay.calls == 5 && f.gameplay.seed == 229283573u,
               "guaranteed retries check row index, fifth draw installs referenced agenda");
    }
}

void test_ai_and_teams() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.config;
    g.InitializePlayerManager();
    f.slot(1, barbarian, 1);
    f.slot(2, free_cities, 1);
    f.slot(3, 0x9876, 1);
    f.slot(4);
    f.slot(5);
    f.slot(6);
    g.InitializePlayers();
    g.InitializeAliveState(5, false);
    g.InitializeLists();
    f.calls.clear();
    g.InitializeAISystems();
    expect(f.calls == Calls{{global_ai_systems}, {ai_post_load, 1}, {ai_post_load, 2},
        {ai_post_load, 3}, {ai_post_load, 4}, {ai_post_load, 6}, {war, 1, 3}, {war, 1, 4},
        {war, 1, 5}, {war, 1, 6}, {war, 2, 4}, {war, 2, 5}, {war, 2, 6}}, "initial wars include dead");
    f.calls.clear();
    g.InitializePlayerHistoricalAgendas();
    expect(f.calls == Calls{{historical_agenda, 4, 7}}, "skip absent historical agendas");
    c.start_era = classical;
    c.eras = {{classical, 1}, {medieval, 2}, {ancient, 0}};
    c.random_agendas = {{2, 1, {4, 8}, 1}, {0, 2, {4, 8}, 5}, {0, 3, {4, 8}, 6}, {1, 4, {4, 8}, 7}};
    g.InitializePlayerRandomAgendasForEra(1);
    g.InitializePlayerRandomAgendas();
    expect(f.agendas == decltype(f.agendas){{1, 4, 7}, {0, 2, 5}, {0, 3, 6}, {2, 1, 1}},
           "filter by chronology, visit collection order");
    f.calls.clear();
    g.PlaceOnSameTeam(6, 4);
    expect(f.calls == Calls{{permanent_alliance, 6, 4}, {permanent_alliance, 4, 6},
           {recheck_visibility, 6, 4}, {recheck_visibility, 4, 6}}, "team direction");
    f.calls.clear();
    for (Id id : {3, 4, 5, 6}) c.slots[id].team = 2;
    f.observe = [&](Step step) { if (step == permanent_alliance) c.slots[6].team = -1; };
    g.InitializeTeams();
    expect(f.calls.size() == 12 && f.calls[0] == Call{permanent_alliance, 3, 4} &&
           f.calls[4] == Call{permanent_alliance, 3, 6} && f.calls[8] == Call{permanent_alliance, 4, 6},
           "team pairs fixed before effects");
    f.calls.clear();
    g.InitializeVictoryConditions();
    expect(f.calls == Calls{{global_defeats}, {player_victory, 1}, {player_victory, 2},
           {player_victory, 3}, {player_victory, 4}, {player_victory, 6}}, "victory order");
}

void test_positioner() {
    Fixture f;
    auto& g = f.game;
    auto& starts = g.starts;
    constexpr StartPosInfo random{StartType::random_major};
    constexpr StartPosInfo owner{StartType::player, 2};
    expect(owner == StartPosInfo{StartType::player, 2} &&
           owner != StartPosInfo{StartType::player, 3} && owner != StartPosInfo{StartType::leader, 2},
           "both start fields matter");
    g.SetPlotStartPositionState(-1, true);
    expect(f.calls.empty(), "invalid plot ignored");
    g.SetPlotStartPositionState(2, true);
    expect(starts.starting_plots.contains(2), "starting flag");
    g.SetPlotStartPositionState(2, false);
    expect(starts.starting_plots.empty(), "clear starting flag");
    for (Id plot : {27, 5, 16}) g.SetStartPosition(plot, random);
    expect(starts.GetStartPosition(random) == 5 && starts.GetStartPosition(owner) == -1 &&
           starts.GetStartPositionCount(random) == 3 && starts.GetStartPositionByIndex(-1, random) == 5 &&
           starts.GetStartPositionByIndex(1, random) == 16 &&
           starts.GetStartPositionByIndex(3, random) == -1, "sorted matching plots");
    g.SetPlayerStartPositionConfig(3, 16);
    expect(f.config.slots[3].position == PlotCoord{6, 1} && g.players[3].location == invalid,
           "configuration before player exists");
    g.SetPlayerStartPositionConfig(3, 99);
    expect(f.config.slots[3].position == invalid, "out of map");
    f.turn.players[2].valid = true;
    g.SetLocation(2, {7, 2});
    expect(starts.positions.at(27) == owner && f.config.slots[2].position == PlotCoord{7, 2},
           "nested position update");
    f.calls.clear();
    g.SetLocation(2, {7, 2});
    g.SetStartPosition(27, owner);
    expect(f.calls.empty(), "same configuration and position");
    g.SetStartPosition(5, owner);
    expect(f.calls == Calls{{plot_start_state, 27, 0}, {position_configuration, 2},
           {plot_start_state, 5, 1}, {position_configuration, 2}} &&
           g.players[2].location == PlotCoord{5, 0} && !starts.positions.contains(27),
           "move unique owner");
    f.calls.clear();
    g.SetStartPosition(5, random);
    expect(f.calls == Calls{{position_configuration, 2}, {plot_start_state, 5, 1}} &&
           g.players[2].location == invalid, "displace player");
    g.ClearStartPosition(5);
    g.SetStartPosition(16, {StartType::empty});
    expect(starts.positions.empty() && starts.starting_plots.empty(), "erase plot records");
    g.SetLocation(2, {1, 1});
    g.SetLocation(2, invalid);
    expect(starts.positions.empty() && f.config.slots[2].position == invalid, "clear via player");
}

void test_scratch_position() {
    Fixture f;
    auto& g = f.game;
    auto& config = f.config;
    g.InitializePlayerManager();
    expect(&config.EditPlayerConfiguration(63) == &config.slots[63] &&
           &config.EditPlayerConfiguration(64) == &config.fallback, "inline edit addresses");
    bool rejected = false;
    try {
        (void)config.EditPlayerConfiguration(65);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    expect(rejected, "unsafe edit past scratch rejected");
    f.calls.clear();
    g.SetPlayerStartPositionConfig(-1, 8);
    g.SetPlayerStartPositionConfig(65, 8);
    expect(f.calls.empty() && config.fallback.position == invalid, "out of range players ignored");
    g.SetPlayerStartPositionConfig(64, 8);
    expect(f.calls == Calls{{position_configuration, 64}} && config.GetPlayerConfiguration(64).position ==
           PlotCoord{8, 0} && !g.GetPlayer(64), "configuration report without scratch instance");
    auto* scratch = g.GetScratchPlayer(false);
    expect(scratch && scratch->IsScratch(), "scratch allocated");
    f.calls.clear();
    f.observe = [&](Step step) {
        if (step == position_configuration)
            expect(scratch->location == config.fallback.position, "position visible before report");
    };
    g.SetPlayerStartPositionConfig(64, 24);
    expect(scratch->location == PlotCoord{4, 2} && g.starts.positions.empty() &&
           f.calls == Calls{{position_configuration, 64}}, "direct scratch write avoids nested placement");
    g.SetLocation(64, {6, 3});
    expect(g.starts.positions.at(36) == StartPosInfo{StartType::player, 64} &&
           config.fallback.position == PlotCoord{6, 3}, "scratch location installs player marker");
    f.calls.clear();
    g.ClearPlayerStartPositionConfig(-1);
    g.ClearPlayerStartPositionConfig(65);
    expect(f.calls.empty(), "configuration clear rejects invalid player IDs");
    g.ClearPlayerStartPositionConfig(64);
    expect(config.fallback.position == invalid && scratch->location == invalid &&
           f.calls == Calls{{position_configuration, 64}} && g.starts.positions.contains(36),
           "configuration clear leaves the map marker for the positioner");
    g.ClearStartPosition(36);
    expect(config.fallback.position == invalid && scratch->location == invalid &&
           config.slots[63].position == invalid && !g.scratch_turn.alive && g.GetAlive().empty(),
           "clearing a marker reaches scratch only");
}

void test_start_selection() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.config;
    g.InitializePlayerManager();
    for (Id id = 0; id <= 8; ++id) f.slot(id);
    f.slot(9, 0x4567, 1);
    f.slot(62, free_cities, 1);
    f.slot(63, barbarian, 1);
    c.slots[63].era = medieval;
    c.slots[62].era = classical;
    g.InitializePlayers();
    auto& p = g.players;
    p[0].location = {0, 0};
    p[0].capital = {8, 1};
    p[1].capital = {1, 0};
    p[1].settler = {9, 1};
    p[2].settler = {2, 0};
    p[2].first_unit = {9, 1};
    p[3].first_unit = {3, 0};
    c.slots[3].position = {6, 4};
    c.slots[4].position = {4, 0};
    c.slots[5].position = {2, 999};
    p[63].capital = {9, 5};
    g.SetStartPosition(5, {StartType::leader, 0});
    g.SetStartPosition(6, {StartType::civilization, 0});
    g.SetStartPosition(7, {StartType::random_major});
    g.SetStartPosition(8, {StartType::random_major});
    g.SetStartPosition(9, {StartType::random_minor});
    f.calls.clear();
    f.gameplay.Initialize(2);
    expect(g.InitializePlayersFromStartPositions(false), "complete roster");
    for (Id id = 0; id < 10; ++id) {
        const Id plot = id == 7 ? 8 : id == 8 ? 7 : id;
        expect(p[id].location == PlotCoord{plot, 0}, "location priority");
    }
    expect(p[62].location == invalid && p[63].location == invalid &&
           f.gameplay.calls == 1 && f.gameplay.seed == 2207042835u && !f.map_random.calls,
           "special slots and exactly one gameplay draw");
    expect(Calls(f.calls.end() - 4, f.calls.end()) == Calls{{starting_state, 9},
           {previous_techs, 63, 2}, {previous_civics, 63, 2}, {ai_start_positions}},
           "late special slots receive previous era unlocks");
    Fixture retry;
    retry.slot(0);
    auto& setup = retry.game;
    setup.InitializePlayerManager();
    setup.InitializePlayers();
    retry.calls.clear();
    expect(!setup.InitializePlayersFromStartPositions(false) && retry.calls.empty(), "no fallback");
    setup.SetStartPosition(30, {StartType::random_minor});
    expect(!setup.InitializePlayersFromStartPositions(true) && !retry.saw(create_generator),
           "existing position suppresses fallback");
    setup.ClearStartPosition(30);
    retry.assign = [&] { setup.SetLocation(0, {4, 1}); };
    retry.assigned = false;
    expect(!setup.InitializePlayersFromStartPositions(true) && retry.saw(destroy_generator) &&
           !retry.saw(starting_state) && setup.players[0].location == PlotCoord{4, 1},
           "failed generator status survives successful location check");
    setup.SetLocation(0, invalid);
    retry.assigned = true;
    expect(setup.InitializePlayersFromStartPositions(true) && retry.saw(starting_state), "assign fallback");
    retry.config.world_builder = true;
    retry.calls.clear();
    expect(setup.InitializePlayersFromStartPositions(false) && retry.calls.empty(), "builder bypass");
}

void test_visibility_setup() {
    Fixture f;
    auto& g = f.game;
    GameCore::Map::Player::Visibility::Manager sight{g};
    g.visibility = &sight;
    f.slot(5);
    f.config.slots[5].position = {3, 0};
    f.observe = [&](Step step) {
        if (step == initialize_map) expect(!sight.IsValid(5), "sight awaits map");
        if (step == map_generated) {
            expect(sight.IsValid(5) && sight.GetVisibility(5).GetPlayerID() == 5 &&
                   sight.GetVisibility(1000).IsRevealed(59) && !sight.GetVisibility(5).IsRevealed(59) &&
                   sight.AreVisibilityUpdateMessagesDisabled(), "visibility layers before starting grants");
        }
    };
    expect(g.InitializeNewGame() && !f.saw(visibility_player) && sight.GetPlayerCount() == 1 &&
           !sight.AreVisibilityUpdateMessagesDisabled(), "initial roster and restored message switch");
    f.slot(2);
    g.ManagerInitializePlayer(2, 0);
    expect(sight.GetPlayerCount() == 2 && sight.GetVisibility(2).GetPlayerID() == 2 &&
           !sight.GetVisibility(2).IsRevealed(0), "late allocation gets fresh sight");
}

void test_config_participants() {
    GameCore::Configuration::Game::Instance config;
    for (Id status = -1; status <= 6; ++status) {
        GameCore::Configuration::Player::Instance slot;
        slot.status = status;
        const bool possible = status == 0 || status == 1 || status == 3 || status == 5;
        expect(slot.IsPossibleParticipant() == possible &&
               slot.IsAvailable() == (status == 0 || status == 5) &&
               slot.IsObserver() == (status == 4) &&
               slot.IsInUse() == (possible || status == 4), "slot status predicates");
    }
    auto& slots = config.slots;
    slots[0].status = 4;
    slots[2].status = 5;
    slots[3].status = 0;
    slots[8] = GameCore::Configuration::Player::Instance{1, 100, 200, major};
    slots[9] = GameCore::Configuration::Player::Instance{3, 101, 200, Simulation::Religion::minor_level};
    slots[10] = GameCore::Configuration::Player::Instance{1, 100, 201, Simulation::Religion::minor_level};
    slots[11] = GameCore::Configuration::Player::Instance{1, 100, 200, Simulation::Religion::minor_level};
    slots[12] = slots[11];
    expect(!slots[8].IsMinor() && slots[11].IsMinor() && !slots[0].IsMinor(),
           "only the exact minor level matches");
    expect(config.FindMatchingPlayer(slots[12]) == -1, "unrefreshed participant IDs");
    config.UpdatePlayerLists();
    expect(config.participants == Ids{8, 9, 10, 11, 12} &&
           config.FindMatchingPlayer(slots[12]) == 11 &&
           config.GetFirstAvailablePlayer() == 2 && config.GetFirstNotInUsePlayer() == 1,
           "match level, civilization and leader in cached order");
    slots.fill(GameCore::Configuration::Player::Instance{1});
    expect(config.GetFirstAvailablePlayer() == -1 && config.GetFirstNotInUsePlayer() == -1,
           "all slots occupied");
}

void test_world_builder_slot_reset() {
    GameCore::Configuration::Game::Instance config;
    auto& slot = config.slots[7];
    slot = {1, 11, 12, major, 4, 15, 16, true, {8, 9}};
    slot.civilization_name = "CIV";
    slot.description = slot.short_description = "OLD";
    slot.leader_name = "LEADER";
    slot.display_name = slot.nickname = "NAME";
    slot.leader_pool = 27;
    slot.leader_values = "KEEP";
    slot.civilization_adjective = "KEEP";
    slot.human_required = slot.hidden = true;
    for (const char* key : {"CIVILIZATION_TYPE_ID", "CIVILIZATION_TYPE_NAME", "CIVILIZATION_DESCRIPTION",
                            "CIVILIZATION_SHORT_DESCRIPTION", "LEADER_TYPE_ID", "LEADER_TYPE_NAME",
                            "LEADER_DESCRIPTION", "LEADER_SHORT_DESCRIPTION", "LEADER_NAME",
                            "LEADER_RANDOM_POOL_ID", "TEAM", "NICK_NAME"})
        slot.variants.SetVariant(MakeHash(key), "old");
    slot.variants.SetVariant(MakeHash("SLOT_STATUS"), 1);
    slot.variants.SetVariant(MakeHash("HUMAN_REQUIRED"), true);
    slot.variants.SetVariant(MakeHash("CUSTOM"), 42);
    config.UpdatePlayerLists();
    auto copy = config;
    copy.game_mode = 0x10ff95a6;
    auto detached = copy.slots[7];
    detached.UnInitialize();
    expect(detached.IsHumanRequired(), "a standalone player copy has no cloud manager");
    auto& cloud = copy.slots[7];
    cloud.UnInitialize();
    expect(copy.GetParticipants().empty() && copy.GetParticipantsIDs().empty() &&
           config.GetParticipants().at(0) == &slot && slot.IsHumanRequired() &&
           !cloud.IsHumanRequired() && cloud.variants.contains(MakeHash("HUMAN_REQUIRED")) &&
           !bool(cloud.variants.GetVariant(MakeHash("HUMAN_REQUIRED"))),
           "cloud reset clears the requirement and updates only the copy's participant lists");
    copy = config;
    copy.slots[7].UnInitialize();
    expect(copy.GetParticipants().empty() && config.GetParticipantsIDs() == Ids{7},
           "configuration assignment retains destination ownership");
    slot.UnInitialize();
    expect(config.GetParticipants().empty() && config.GetParticipantsIDs().empty() &&
           slot.GetID() == 7 && slot.status == 2 && !slot.civilization && !slot.civilization_name &&
           slot.description.empty() && slot.short_description.empty() && !slot.leader &&
           !slot.leader_name && slot.display_name.empty() && !slot.leader_pool &&
           slot.team == -1 && slot.nickname.empty(), "reset clears identity and closes the owned slot");
    expect(slot.variants.size() == 3 && slot.variants.GetVariant(MakeHash("SLOT_STATUS")).AsInt() == 2 &&
           bool(slot.variants.GetVariant(MakeHash("HUMAN_REQUIRED"))) &&
           slot.variants.GetVariant(MakeHash("CUSTOM")).AsInt() == 42 && slot.human_required &&
           slot.hidden && slot.alive && slot.level == major && slot.handicap == 15 && slot.era == 16 &&
           slot.position == PlotCoord{8, 9} && slot.leader_values == "KEEP" && slot.civilization_adjective == "KEEP",
           "only the native keys are removed and offline requirements survive");
}

void test_world_builder_input() {
    using MapReader = GameCore::WorldBuilder::Map::Serializer;
    using PlayerReader = GameCore::WorldBuilder::Player::Serializer;
    using Globals = GameCore::Context::Globals;
    struct RestoreContext {
        decltype(Globals::ms_pkCurrentContext) previous = Globals::ms_pkCurrentContext;
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    Fixture f;
    Test::DefinitionContext live(f.game);
    live.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    sqlite3* handle = nullptr;
    expect(sqlite3_open(":memory:", &handle) == 0, "open map fixture");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> owner(handle, sqlite3_close);
    Database::SQLiteConnection db(handle);
    auto execute = [&](const char* sql) {
        expect(sqlite3_exec(handle, sql, nullptr, nullptr, nullptr) == 0, "prepare map fixture");
    };
    auto& config = f.config;
    auto& map = config.EditMapConfiguration();
    map.SetMapSize(123);
    expect(!MapReader::ReadConfiguration(&db, config) && map.GetMapSize() == 123,
           "absent map table keeps map size");
    execute(R"(
        CREATE TABLE Map(ID, MapSizeType);
        INSERT INTO Map VALUES ('Other','MAPSIZE_DUEL');
        CREATE TABLE MapAttributes(Name,Value);
        INSERT INTO MapAttributes VALUES ('MapScript','a.lua'), ('Ruleset','OTHER');
        CREATE TABLE Players(ID, CivilizationType, LeaderType, CivilizationLevelType,
                             AgendaType, Status, Handicap, StartingPosition, Color, Initialized);
        INSERT INTO Players VALUES
            (-1,'UNDEFINED','UNDEFINED','L',NULL,'AI',NULL,'10,12',NULL,0),
            (2,'UNDEFINED','UNDEFINED','L','AGENDA_A','aI',NULL,'-4,7,9','COLOR_A',0),
            (3,'MISSING','UNDEFINED','L',NULL,'Human',NULL,'4,5',NULL,1),
            (4,'UNDEFINED','RANDOM','L',NULL,'AI',NULL,'8,1',NULL,1),
            (5,'RANDOM','MISSING','L',NULL,'Taken',NULL,'13','UNDEFINED',1),
            (6,'UNDEFINED','UNDEFINED','L',NULL,'Observer',NULL,'invalid','RANDOM',1),
            (64,'UNDEFINED','UNDEFINED','L',NULL,'Closed',NULL,'6,7',NULL,1),
            (65,'UNDEFINED','UNDEFINED','L',NULL,'AI',NULL,'1,2',NULL,1);
    )");
    expect(!MapReader::ReadRequiredConfiguration(&db, config) && map.GetMapSize() == 123 &&
           !map.HasScript(), "only Default selects a size and attributes leave script alone");
    execute("INSERT INTO Map VALUES ('Default','MAPSIZE_TINY')");
    expect(MapReader::ReadRequiredConfiguration(&db, config) &&
           Hash(map.GetMapSize()) == MakeHash("MAPSIZE_TINY"), "current map size");
    auto& slots = config.slots;
    slots[3].position = {33, 44};
    slots[3].team = 9;
    slots[3].nickname = "before";
    slots[3].color = 17;
    expect(PlayerReader::ReadConfiguration(&db, config) && f.game.IsPlayerManagerInitialized(),
           "read current player rows through the active roster");
    expect(slots[2].status == 1 && slots[2].position == PlotCoord{-4, 7} &&
           slots[2].agenda == MakeHash("AGENDA_A") && slots[2].color == MakeHash("COLOR_A"),
           "AI status, decimal pair, agenda and color even with Initialized zero");
    expect(slots[3].status == 2 && slots[3].position == PlotCoord{33, 44} &&
           slots[3].color == 17 && slots[3].team == -1 && slots[3].nickname.empty(),
           "missing civilization closes slot and preserves fields outside reset");
    expect(slots[4].status == 2 && slots[5].status == 0 && slots[5].position == invalid &&
           slots[5].color == 0 && slots[6].status == 3 && slots[6].color == none &&
           slots[6].position == invalid, "asymmetric RANDOM checks and native status fallthrough");

    using Schema = GameCore::WorldBuilder::SerializationDatabase;
    expect(!Schema::ColumnExists(&db, "PlayerAttributes", "Type") &&
           !Schema::ColumnExists(&db, "bad'quote", "Type") && !slots[2].starting_era_name,
           "missing table and failed pragma preparation leave the era unset");
    execute(R"(
        CREATE TABLE PlayerAttributes(ID, type, Name, Value);
        INSERT INTO PlayerAttributes VALUES (2,'Era','WRONG_CASE',NULL);
    )");
    expect(Schema::ColumnExists(&db, "PlayerAttributes", "type") &&
           !Schema::ColumnExists(&db, "PlayerAttributes", "Type") &&
           PlayerReader::ReadConfiguration(&db, config) && !slots[2].starting_era_name,
           "column names must match exactly even when SQLite accepts the spelling");
    execute(R"(
        DROP TABLE PlayerAttributes;
        CREATE TABLE PlayerAttributes(ID, Type, Name);
        INSERT INTO PlayerAttributes VALUES (2,'Era','INCOMPLETE');
    )");
    expect(Schema::ColumnExists(&db, "PlayerAttributes", "Type") &&
           !Schema::ColumnExists(&db, "PlayerAttributes", "Value") &&
           PlayerReader::ReadConfiguration(&db, config) && !slots[2].starting_era_name,
           "failed attribute query does not reject player rows");
    execute(R"(
        ALTER TABLE PlayerAttributes ADD COLUMN Value;
        INSERT INTO PlayerAttributes VALUES
            (2,'eRa','ERA_LAST','IGNORED'),
            (2,'Other','IGNORED','Era'),
            (2,NULL,'IGNORED',NULL),
            (3,'Era','CLOSED',NULL),
            (5,'Era',NULL,'IGNORED'),
            (6,'Era','ERA_FIRST',NULL),
            (6,'ERA','undefined',NULL),
            (-1,'Era','SCRATCH',NULL),
            (64,'Era','ROW_ID',NULL),
            (65,'Era','OUT_OF_RANGE',NULL);
    )");
    expect(PlayerReader::ReadConfiguration(&db, config) &&
           slots[2].starting_era_name == "ERA_LAST" && !slots[3].starting_era_name &&
           slots[5].starting_era_name == "" && !slots[6].starting_era_name,
           "accepted slots apply Era names in query order, including default and unset values");
    expect(config.fallback.starting_era_name == "SCRATCH",
           "attribute binding uses the scratch slot ID instead of the Players row ID");
    execute("PRAGMA query_only=ON");
    auto& omitted = slots[17];
    omitted.SetSlotStatus(1, &config);
    omitted.variants.SetVariant(MakeHash("LEADER_SHORT_DESCRIPTION"), "stale");
    omitted.SetStartingEraTypeName("ERA_KEEP");
    expect(PlayerReader::ReadConfiguration(&db, config) && omitted.status == 2 &&
           !omitted.variants.contains(MakeHash("LEADER_SHORT_DESCRIPTION")) &&
           omitted.starting_era_name == "ERA_KEEP" && slots[2].status == 1 &&
           slots[2].variants.GetVariant(MakeHash("SLOT_STATUS")).AsInt() == 1 &&
           slots[2].starting_era_name == "ERA_LAST",
           "a repeated read resets omitted slots and reapplies status and era on a query-only connection");
    expect(PlayerReader::ReadRequiredConfiguration(&db, config) &&
           slots[3].position == PlotCoord{4, 5} && slots[3].status == 2 && slots[3].color == 17 &&
           config.fallback.position == PlotCoord{6, 7},
           "required read updates positions independently and bounds scratch ID");
}

void test_scripted_values() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.config;
    MapFiles files;
    g.map_files = &files;
    std::string path = "unchanged";
    expect(!g.ResolveScriptPath(path) && path == "unchanged" && !g.OpenWorldBuilderMap() &&
           g.ResolveScriptedValues(), "missing path is a successful preflight no-op");
    c.EditMapConfiguration().SetScript("raw.lua");
    files.resolve = [](std::string_view) -> std::optional<std::string> { return {}; };
    expect(g.ResolveScriptPath(path) && path == "raw.lua" && !g.OpenWorldBuilderMap(),
           "failed engine resolution preserves a raw script");
    files.resolve = [](std::string_view name) {
        expect(name == "raw.lua", "original path supplied");
        return "maps/test.Civ6Map";
    };
    GameCore::WorldBuilder::IDatabasePtr database = nullptr;
    Id opens = 0;
    files.database = [&] { return database; };
    files.open = [&](std::string_view file) {
        expect(file == "maps/test.Civ6Map", "resolved path supplied");
        ++opens;
        return true;
    };
    expect(g.ResolveScriptedValues() && opens == 1, "database unavailable after open");

    using Globals = GameCore::Context::Globals;
    struct RestoreContext {
        decltype(Globals::ms_pkCurrentContext) previous = Globals::ms_pkCurrentContext;
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto fixture = [](const char* sql) {
        sqlite3* raw = nullptr;
        expect(sqlite3_open(":memory:", &raw) == 0, "open scripted player fixture");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        expect(sqlite3_exec(raw, sql, nullptr, nullptr, nullptr) == 0, "prepare scripted player fixture");
        return db;
    };
    auto gameplay = fixture(R"(
        CREATE TABLE CivilizationLeaders(CivilizationType, LeaderType);
        INSERT INTO CivilizationLeaders VALUES ('X','A'), ('Y','B'), ('Z','C');
        CREATE TABLE HistoricalAgendas(LeaderType, AgendaType);
        INSERT INTO HistoricalAgendas VALUES ('A','DEFAULT_AGENDA');
        PRAGMA query_only=ON;
    )");
    auto map = fixture(R"(
        CREATE TABLE Players(ID, CivilizationType, LeaderType, CivilizationLevelType,
                             AgendaType, Status, Handicap, StartingPosition, Color, Initialized);
        INSERT INTO Players VALUES
            (0,'UNDEFINED','UNDEFINED','CIVILIZATION_LEVEL_FULL_CIV',NULL,'Human',NULL,NULL,NULL,1),
            (5,'Z','C','OLD',NULL,'AI',NULL,'5,1',NULL,1),
            (1,'UNDEFINED','A','OLD','MAP_AGENDA','AI','HANDICAP_MAP','1,7','MAP_COLOR',0),
            (2,'Z','C','OLD',NULL,'Closed',NULL,NULL,NULL,1),
            (3,'Y','UNDEFINED','OLD',NULL,'AI',NULL,'3,1',NULL,1),
            (6,'Z','C','OLD',NULL,'AI',NULL,'6,1',NULL,1);
        CREATE TABLE PlayerAttributes(ID, Type, Name, Value);
        INSERT INTO PlayerAttributes VALUES (1,'Era','ERA_MAP',NULL);
        PRAGMA query_only=ON;
    )");
    Test::DefinitionContext live(g);
    live.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(gameplay.get());
    namespace Def = GameCore::Definition;
    auto& repo = live.context.m_pkDefinitions = std::make_unique<Def::Repository>();
    auto& civs = const_cast<Def::CivilizationCollection&>(repo->GetCivilizationDefinitions());
    auto& leaders = const_cast<Def::LeaderCollection&>(repo->GetLeaderDefinitions());
    for (auto [name, leader] : {std::pair{"X", "A"}, {"Y", "B"}, {"Z", "C"}}) {
        auto civ = std::make_unique<Def::Civilization>();
        civ->SetCivilizationType(name);
        civ->SetStartingCivilizationLevelType("CIVILIZATION_LEVEL_CITY_STATE");
        civ->SetCollectionIndex(civs.size());
        civs.push_back(std::move(civ));
        auto row = std::make_unique<Def::Leader>();
        row->SetLeaderType(leader);
        row->SetName(leader);
        row->SetCollectionIndex(leaders.size());
        leaders.push_back(std::move(row));
    }
    Database::SQLiteConnection empty(gameplay.get()), db(map.get());
    database = &empty;
    auto& match = c.slots[2];
    match.SetCivilizationLevelTypeName("CIVILIZATION_LEVEL_CITY_STATE");
    match.SetCivilizationTypeName("X");
    match.SetLeaderTypeName("A");
    match.status = 1;
    match.team = 11;
    match.variants.SetVariant(MakeHash("CUSTOM"), 42);
    c.slots[4].status = 0;
    expect(g.ResolveScriptedValues() && opens == 1 && g.IsPlayerManagerInitialized() &&
           c.participants == Ids{2} && match.team == 11,
           "reuse open database and refresh the active configuration even without Players");
    database = &db;
    c.city_state_count = 0;
    expect(g.ResolveScriptedValues() && match.team == 11 && c.participants == Ids{2},
           "zero city state count");
    c.city_state_count = 2;
    expect(g.ResolveScriptedValues() && c.participants == Ids{2, 4} &&
           match.GetID() == 2 && match.team == -1 && !match.variants.contains(MakeHash("CUSTOM")) &&
           match.civilization_name == "X" && match.display_name == "A" &&
           match.agenda_name == "MAP_AGENDA" && match.color == MakeHash("MAP_COLOR") &&
           match.handicap == MakeHash("HANDICAP_MAP") && match.position == PlotCoord{1, 7} &&
           match.GetStartingEraTypeID() == MakeHash("ERA_MAP") &&
           match.variants.contains(MakeHash("STARTING_ERA_TYPE_NAME")) &&
           c.slots[4].leader_name == "B" && c.slots[4].position == PlotCoord{3, 1},
           "match defaulted minor before available slot, replace values with map overrides");
    c.city_state_count = -1;
    expect(g.ResolveScriptedValues() && c.participants == Ids{0, 1, 2, 4} &&
           c.slots[0].position == PlotCoord{5, 1} && c.slots[1].position == PlotCoord{6, 1} &&
           c.GetParticipants()[2] == &match && opens == 1,
           "unbounded repeated read only adds newly occupied slots to participants at the end");
    match.UnInitialize();
    expect(c.participants == Ids{0, 1, 4}, "copied slot still updates its destination owner");
    c.slots.fill(GameCore::Configuration::Player::Instance{3, 64, 64, major});
    c.UpdatePlayerLists();
    expect(g.ResolveScriptedValues() && c.participants.size() == 64 &&
           c.GetParticipatingPlayerCount(true) == 64 && !f.gameplay.calls && !f.map_random.calls,
           "exhausted destinations are skipped without random draws");
    g.CloseWorldBuilderMap();
    expect(f.calls == Calls{{close_world_builder_map}}, "explicit close after setup");
}

void test_random_resolution() {
    Fixture f;
    auto& g = f.game;
    auto& c = f.config;
    f.slot(2);
    f.slot(3, Simulation::Religion::minor_level, 1);
    c.UpdatePlayerLists();
    Ids calls;
    bool leaders = false, states = true;
    RandomResolution resolution;
    resolution.all_leaders = [&] {
        calls.push_back(-1);
        return RandomResolution::Pool{{"leader", "civilization"}};
    };
    resolution.resolve_leader = [&](Id id, GameCore::Configuration::Game::Instance& config, const auto& pool) {
        expect(&config == &c && pool.size() == 1 && pool[0].first == "leader", "shared leader pool");
        calls.push_back(id);
        config.slots[id].team = id;
        return id != 2 || leaders;
    };
    resolution.city_states = [&](GameCore::Configuration::Game::Instance& config) {
        expect(config.slots[3].team == 3, "all leader effects applied");
        calls.push_back(-2);
        return states;
    };
    expect(!g.ResolveRandomLeaders(resolution) && calls == Ids{-1, 2, 3},
           "continue through all participants after failure");
    for (auto [l, s] : {std::pair{false, true}, {true, false}, {true, true}}) {
        calls.clear();
        leaders = l;
        states = s;
        expect(g.ResolveRandomValues(resolution) == (l && s) && calls == Ids{-1, 2, 3, -2},
               "city state resolver always follows leaders");
    }
    calls.clear();
    c.world_builder = true;
    expect(g.ResolveRandomValues(resolution) && calls.empty() && !f.gameplay.calls && !f.map_random.calls,
           "editor skips random resolution");
}

void test_world_builder_map() {
    for (Id outcome = 0; outcome < 3; ++outcome) {
        Fixture f;
        f.slot(0);
        f.game.visibility_disabled = true;
        MapFiles files;
        constexpr auto script = "worlds/example.v2.cIv6MaP";
        f.config.EditMapConfiguration().SetScript(script);
        f.game.map_files = &files;
        bool loaded = false, reported = false;
        files.open = [&](std::string_view path) { return path == script && outcome > 0; };
        files.report_open_error = [&](std::string_view path, Hash cause, Hash key) {
            expect(path == script && cause == 0xc6e8b941 && key == 0x45f5245b,
                   "serialized map error details");
            reported = true;
        };
        files.load_state = [&](std::string_view path) {
            expect(path == "worlds/example.v2.lua" && f.saw(starting_state) &&
                   !f.saw(load_gameplay_scripts), "companion loaded between starts and gameplay");
            loaded = true;
        };
        f.observe = [&](Step step) {
            if (step == read_game_state) f.game.DisableVisibilityUpdateMessages(false);
            if (step == map_generated) {
                expect(!f.game.visibility_disabled && f.calls.back().first == 0x19a71e52,
                       "serialized signal before suppressing visibility again");
            }
        };
        f.assign = [&] {
            expect(f.game.visibility_disabled, "suppressed before fallback placement");
            if (outcome == 2) f.game.SetLocation(0, {3, 1});
        };
        expect(f.game.InitializeNewGame() == (outcome == 2) && (outcome == 2) == loaded &&
               reported == (outcome == 0) && f.game.visibility_disabled &&
               !f.game.IsGenerating() && f.calls.back().step == close_world_builder_map &&
               f.map_random.resets == 1 && !f.saw(initialize_map), "serialized setup result");
        if (!outcome) {
            expect(!f.saw(resolve_player_remapping), "no reads for failed open");
            continue;
        }
        const auto it = std::ranges::find(f.calls, resolve_player_remapping, &Call::step);
        Calls expected{{resolve_player_remapping}, {read_required_configuration}, {read_game_state},
                       {map_generated, 0x19a71e52}, {create_generator}};
        if (loaded) {
            expected.push_back({plot_start_state, 13, 1});
            expected.push_back({position_configuration, 0});
        }
        expected.push_back({destroy_generator});
        expect(static_cast<std::size_t>(f.calls.end() - it) >= expected.size() &&
               std::equal(expected.begin(), expected.end(), it), "serialization and fallback order");
        expect(f.saw(load_gameplay_scripts) == loaded &&
               f.errors == (loaded ? std::vector<Error>{} : std::vector{Error::initialize_players}),
               "serialized start failure blocks gameplay scripts");
    }
}

void test_new_game() {
    Fixture f;
    auto& g = f.game;
    MapParameters params{34, 28, 66, -51, false, true, 8};
    expect(params.width == 34 && params.height == 28 && params.top_latitude == 66 &&
           params.bottom_latitude == -51 && !params.wrap_x && params.wrap_y && params.size == 8,
           "map parameters");
    expect(!g.IsGenerating() && !g.DisableVisibilityUpdateMessages(true) &&
           g.DisableVisibilityUpdateMessages(false), "visibility exchange");
    f.slot(0);
    f.slot(1);
    f.config.slots[0].position = {3, 0};
    f.config.slots[1].position = {7, 0};
    f.map_random.seed = 123;
    f.map_random.calls = 3;
    f.observe = [&](Step step) {
        expect(g.IsGenerating(), "generation lifetime");
        if (step == map_init_data) expect(f.map_random.seed == 123, "map data before reset");
        if (step == initialize_map) {
            expect(f.map_random.seed == 917431 && f.map_random.calls == 3, "reset preserves calls");
            g.DisableVisibilityUpdateMessages(false);
        }
    };
    expect(g.InitializeNewGame() && !g.IsGenerating() && !g.visibility_disabled &&
           f.turn.IsNewTurn() && f.turn.turn == 1 && f.turn.local_player == 0 &&
           f.turn.players[1].alive && f.gameplay.seed == 591941 && !f.gameplay.calls &&
           f.map_random.resets == 2, "successful script game");
    // Archived plantation hotseat startup, pass 0. Pending and AI are external inputs.
    expect(f.turn.GetCurrentPhase() == -1 && !f.turn.NeedsUpdate() && !f.turn.NeedsTurnAdvance() &&
           !f.turn.IsTurnProcessing() && f.turn.players[0].human && !f.turn.players[0].active &&
           !f.turn.players[0].IsTurnActiveComplete() && !f.turn.PlayerDecisionReady(0, false, false),
           "pre-update processor state");
    expect(Calls(f.calls.end() - 15, f.calls.end()) == Calls{{create_generator}, {map_init_data},
           {initialize_map}, {map_generated, 0x1386bf43}, {starting_state, 0}, {starting_state, 1},
           {ai_start_positions}, {destroy_generator}, {load_gameplay_scripts}, {global_defeats},
           {player_victory, 0}, {player_victory, 1}, {new_game_lua}, {new_game_signal},
           {close_world_builder_map}}, "generation and script order");
    for (auto script : {Script::missing, Script::other, Script::world_builder_map}) {
        Fixture fail;
        fail.script = script;
        fail.game.visibility_disabled = true;
        expect(!fail.game.InitializeNewGame() && fail.game.visibility_disabled &&
               !fail.game.IsGenerating() && fail.map_random.resets == 1 &&
               !fail.saw(create_generator) && fail.saw(close_world_builder_map), "script rejection");
    }
    for (bool generated : {false, true}) {
        Fixture fail;
        fail.slot(1);
        fail.generated = generated;
        expect(!fail.game.InitializeNewGame() && !fail.game.IsGenerating() &&
               !fail.game.visibility_disabled && fail.turn.players[1].valid &&
               fail.saw(map_generated) == generated && fail.saw(destroy_generator) &&
               !fail.saw(load_gameplay_scripts) && fail.saw(close_world_builder_map) &&
               fail.errors == std::vector<Error>{generated ? Error::initialize_players : Error::generate_map},
               "failure leaves roster and unwinds generator");
    }
    {
        Fixture live;
        Test::ScriptHost scripts;
        Test::DefinitionContext owner(live.game);
        live.observe = [&](Step step) {
            if (step == destroy_generator) expect(scripts.queries == 0, "generator before scripts");
            if (step == global_defeats) expect(scripts.queries == 1, "scripts before victory");
        };
        expect(live.game.InitializeNewGame() && scripts.queries == 1 &&
               !live.saw(load_gameplay_scripts) && live.saw(new_game_signal),
               "missing gameplay file does not abort startup");
    }
    Fixture builder;
    builder.config.world_builder = true;
    builder.config.EditMapConfiguration().SetMapWorldWrap(false);
    expect(builder.game.InitializeNewGame() && builder.config.GetMapConfiguration().IsWorldBuilder() &&
           !builder.game.parameters->wrap_x && !builder.saw(global_ai_systems) &&
           builder.saw(load_gameplay_scripts) && !builder.saw(global_defeats) &&
           !builder.saw(new_game_lua), "builder script branch");
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2) {
            benchmark_configuration(argv[1]);
            return 0;
        }
        test_start_era_values();
        test_configuration_root();
        test_configuration_load();
        test_target_binding();
        test_configuration_options();
        test_slot_values();
        test_slot_names();
        test_slot_defaults();
        test_calendar();
        test_calendar_initialization();
        test_post_initialize();
        test_phase_setup();
        test_processor();
        test_component_startup();
        test_bonus_components();
        test_player_components();
        test_player_lifecycle();
        test_player_lifetime();
        test_player_reset();
        test_player_parameters();
        test_game_setup();
        test_global_startup();
        test_operation_registration();
        test_bound_game_components();
        test_roster_queries();
        test_player_identity();
        test_player_ownership();
        test_component_ownership();
        test_player_lookup();
        test_player_lists();
        test_player_tables();
        test_player_prefix();
        test_rejected_player_prefix();
        test_formation_stream();
        test_formation_reload();
        test_player_fields();
        test_movement_stream();
        test_player_body();
        test_player_stream();
        test_player_stream_boundaries();
        test_loaded_player_views();
        test_archived_roster();
        test_player_startup();
        test_scratch_player();
        test_player_removal();
        test_slots();
        test_players();
        test_agenda_insertion();
        test_random_agendas();
        test_agenda_draws();
        test_ai_and_teams();
        test_positioner();
        test_scratch_position();
        test_start_selection();
        test_visibility_setup();
        test_config_participants();
        test_world_builder_slot_reset();
        test_world_builder_input();
        test_scripted_values();
        test_random_resolution();
        test_world_builder_map();
        test_new_game();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
