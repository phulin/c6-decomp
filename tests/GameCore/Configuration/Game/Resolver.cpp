#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameCore/Censorship/Functions.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/TempArchaeologicalRecord.hpp"
#include <bit>
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Configuration/Game/Resolver.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <iostream>
#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
}

namespace {
using namespace Simulation;
using namespace Simulation::Initialization;
using GameCore::Utilities::MakeHash;
using Pool = LeaderSetup::Pool;
using Indices = LeaderSetup::Indices;

void expect(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Initializer game{config, processor, gameplay, map_random, *this};
    LeaderRules rules;
    LeaderSetup setup{game, rules};
    std::vector<std::pair<Id, Id>> alliances;
    void Run(Step step, Id a, Id b) override {
        if (step == Step::permanent_alliance) alliances.emplace_back(a, b);
    }
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const RandomAgenda&, Id) override {}
    Script ResolveScriptPath() override { return Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(Error, Hash) override { throw std::runtime_error("setup error"); }
};

void test_setup_records() {
    using namespace GameCore::Censorship;
    GameCore::Definition::Civilization civ;
    expect(!IsCivilizationAllowed(nullptr) && IsCivilizationAllowed(&civ), "civilization reference gate");
    expect(!IsTargetedGUID({}) && !IsTargetedGUID({1, 2, 3, {4}}), "Linux GUID filter");
    using Event = std::array<int, 6>;
    using Record = std::array<int, 2>;
    expect(std::bit_cast<Event>(GameCore::Game::PossibleEvent{}) == Event{-1,-1,-1,-1,-1,-1},
           "all event fields absent");
    using GameCore::Game::TempArchaeologicalRecord;
    expect(std::bit_cast<Record>(TempArchaeologicalRecord{}) == Record{0, -1} &&
           std::bit_cast<Record>(TempArchaeologicalRecord{-27, 41}) == Record{-27, 41},
           "priority precedes moment index");
    const LeaderSetup::LeaderPair row{std::string("A\0B", 3), std::string(50, 'C')};
    const auto expected = std::get<1>(row) + "::" + std::get<0>(row);
    expect(LeaderSetup::FormatLeader(row) == expected && LeaderSetup::FormatCustomLeader(row) == expected &&
           LeaderSetup::FormatLeader({}) == "::" && LeaderSetup::FormatCustomLeader({}) == "::",
           "pool diagnostics preserve both names and lengths");
}

void test_enabled_mods() {
    GameCore::Configuration::Game::Instance config;
    expect(config.GetEnabledMods().empty(), "no game values");
    config.SetRuleSet("STANDARD");
    auto& game = *config.EditRootValues().values.at(MakeHash("GAME_ROOT")).entries;
    const auto key = MakeHash("ENABLED_MODS");
    game.SetVariant(key, true);
    expect(config.GetEnabledMods().empty(), "non-vector mods");
    auto rows = std::make_shared<Data::TypedVariantMap>();
    game[key] = Data::TypedVariant{11, 0, 0, rows};
    expect(config.GetEnabledMods().empty(), "empty vector");
    rows->SetVariant(0, false);
    const auto add = [&] {
        auto fields = std::make_shared<Data::TypedVariantMap>();
        (*rows)[rows->GetSize()] = Data::TypedVariant{10, 0, 0, fields};
        return fields;
    };
    const auto id = MakeHash("MOD_ID"), title = MakeHash("MOD_TITLE_KEY");
    add()->SetVariant(title, "missing ID");
    add()->SetVariant(id, 17);
    auto first = add();
    first->SetVariant(id, "alpha");
    first->SetVariant(title, "LOC_ALPHA");
    auto second = add();
    second->SetVariant(id, "beta");
    second->SetVariant(title, 1);
    add()->SetVariant(id, "alpha");
    const auto mods = config.GetEnabledMods();
    expect(mods.size() == 3 && mods[0].first == first->at(id).AsString() &&
           mods[0].second == first->at(title).AsString() && std::string_view(mods[1].first) == "beta" &&
           !*mods[1].second && std::string_view(mods[2].first) == "alpha" && !*mods[2].second,
           "borrow titles and IDs in row order, retain duplicates and default missing titles");

    Data::TypedVariantVector borrowed;
    borrowed.entries.emplace_back(10, 0, 0, second);
    borrowed.entries.emplace_back(10, 0, 0, first);
    game[key] = Data::TypedVariant{11, reinterpret_cast<std::uintptr_t>(&borrowed)};
    const auto live = config.GetEnabledMods();
    expect(live.size() == 2 && live[0].first == mods[1].first && live[1] == mods[0],
           "direct vector view follows current game values");
    game.RemoveVariant(key);
}

void test_names() {
    GameCore::Configuration::Player::Instance s;
    s.SetLeaderTypeName("rAndOm_PoOl1");
    expect(s.leader_pool == 0xaa26c9a0 && s.leader_name == "" && s.leader == none, "first pool");
    s.SetLeaderTypeName("RANDOM_POOL2");
    expect(s.leader_pool == 0x332f981a && s.leader == none, "second pool");
    s.SetLeaderTypeName("LEADER_A");
    s.SetCivilizationTypeName("CIV_A");
    expect(s.leader == 0x64a1e8e6 && !s.leader_pool && s.leader_name == "LEADER_A" &&
           s.civilization == 0x945b5f53 && s.civilization_name == "CIV_A", "store names and hashes");
    for (const char* name : {"", "Random", static_cast<const char*>(nullptr)}) {
        s.SetLeaderTypeName(name);
        s.SetCivilizationTypeName(name);
        expect(s.leader == none && !s.leader_pool && s.civilization == none &&
               s.leader_name == "" && s.civilization_name == "", "random value");
    }
    s.SetLeaderTypeName("Undefined");
    s.SetCivilizationTypeName("UNDEFINED");
    expect(!s.leader_name && !s.civilization_name && !s.leader && !s.civilization, "removed keys");
}

void test_slots() {
    GameCore::Configuration::Game::Instance c;
    auto& s = c.slots[4];
    s.hidden = true;
    s.level = major;
    expect(!s.IsHidden() && !c.IsPlayByCloud(), "hidden applies to participants only");
    c.game_mode = 0x10ff95a6;
    expect(c.IsPlayByCloud(), "cloud mode");
    s.SetSlotStatus(0, &c);
    expect(s.human_required && c.participants.empty(), "open cloud slot");
    s.SetSlotStatus(3, &c);
    expect(s.human_required && s.IsHidden() && c.participants == std::vector<Id>{4},
           "human preserves requirement and updates cached participants");
    s.SetSlotStatus(1, &c);
    expect(!s.human_required, "cloud computer clears requirement");
    c.slots[3].SetSlotStatus(1, nullptr);
    c.slots[5].hidden = true;
    expect(c.GetParticipatingPlayerCount(false) == 2 && c.GetParticipatingPlayerCount(true) == 1 &&
           c.GetHiddenPlayerCount() == 1 && c.participants.size() == 1, "counts scan live slots");

    c.difficulties = {{0x3000, 1}, {0x8000, 0}};
    s.SetHandicapTypeID(0, c);
    expect(s.handicap == 0x8000, "difficulty index");
    s.SetHandicapTypeID(2, c);
    expect(s.handicap == none, "bad difficulty index");
    s.SetHandicapTypeID(0x9000, c);
    expect(s.handicap == 0x9000, "pass through hash");
    s.SetHandicapTypeID(none, c);
    expect(s.handicap == none, "clear override");
}

void test_teams() {
    GameCore::Configuration::Game::Instance c;
    for (Id i : {1, 3, 7, 8, 12}) c.slots[i].status = 3;
    c.slots[2].SetTeam(1);
    c.slots[7].SetTeam(0);
    c.slots[8].SetTeam(0);
    c.slots[12].SetTeam(2);
    expect(c.IsTeamInUse(0) && c.IsTeamInUse(-1) && !c.IsTeamInUse(1), "ignore closed slots");
    c.UpdateMissingTeams();
    expect(c.slots[1].team == 1 && c.slots[3].team == 3 && c.slots[7].team == 0 &&
           c.slots[8].team == 0 && c.slots[0].team == -1 && !c.IsTeamInUse(-1),
           "reserve later explicit teams while filling first available gaps");
    c.slots[8].SetTeam(-1);
    expect(c.slots[8].GetTeam() == -1 && c.IsTeamInUse(0), "clear one team member");
}

void test_team_pairs() {
    Fixture f;
    f.game.InitializePlayerManager();
    for (Id id : {6, 1, 5, 3, 2, 4}) {
        f.config.slots[id] = GameCore::Configuration::Player::Instance{3, 0x2000, 0x3000, major, id == 2 ? -1 : 7};
        f.game.InitializePlayer(id);
    }
    f.game.InitializeLists();
    f.game.InitializeTeams();
    expect(f.alliances == decltype(f.alliances){{1, 6}, {6, 1}, {1, 5}, {5, 1}, {1, 3}, {3, 1},
           {1, 4}, {4, 1}, {5, 6}, {6, 5}, {3, 6}, {6, 3}, {3, 5}, {5, 3}, {3, 4}, {4, 3},
           {4, 6}, {6, 4}, {4, 5}, {5, 4}} && !f.gameplay.calls,
           "team pair storage grows in allocation order with lower ID first and no pair for -1");
}

void test_pool() {
    Fixture f;
    auto& r = f.rules;
    r.leaders = {{"B"}, {"A"}, {"C", true}};
    r.civilizations = {{"Y", major}, {"X", major}, {"Z", barbarian}};
    r.civilization_leaders = {{"A", "X"}, {"C", "Y"}, {"B", "Z"}, {"B", "X"},
                             {"B", "Y"}, {"A", "unknown"}, {"missing", "X"}};
    Pool out{{"prior", "prior"}};
    f.setup.GetAllPossibleLeaders(out);
    expect(out == Pool{{"prior", "prior"}, {"B", "X"}, {"B", "Y"}, {"A", "X"}},
           "append playable rows ordered by leader, ties retain supplied order");
    expect(LeaderSetup::LeaderValue("no separator") == "no separator" &&
           LeaderSetup::LeaderValue("c::x:y") == "y" && LeaderSetup::LeaderValue("c:").empty(),
           "extract text after last colon");
    GameCore::Configuration::Player::Instance s;
    out.clear();
    expect(!f.setup.GetPossibleValuesForPlayer(s, out), "no player-specific value");
    s.leader_values = "X::B,Y:C,B, A,,";
    expect(f.setup.GetPossibleValuesForPlayer(s, out) &&
           out == Pool{{"B", "Z"}, {"B", "X"}, {"B", "Y"}, {"C", "Y"},
                       {"B", "Z"}, {"B", "X"}, {"B", "Y"}},
           "repeat every matching row, ignore prefix, no trimming or playable filter");
    s.leader_values = "unknown";
    out.clear();
    expect(f.setup.GetPossibleValuesForPlayer(s, out) && out.empty(), "valid empty result");
    r.links_available = false;
    f.setup.GetAllPossibleLeaders(out);
    expect(!f.setup.GetPossibleValuesForPlayer(s, out) && out.empty(), "unavailable link query");
}

void test_in_use() {
    Fixture f;
    auto& s = f.config.slots[5];
    s.SetLeaderTypeName("B");
    f.rules.duplicate_leaders = {{"A", "B"}, {"B", "C"}, {"C", "D"}};
    f.rules.civilization_leaders = {{"B", "X"}, {"B", "Y"}};
    f.rules.duplicate_civilizations = {{"X", "W"}, {"Z", "Y"}};
    expect(!f.setup.LeaderInUse("B") && !f.setup.CivilizationInUse("Y"), "cached participants only");
    f.config.participants = {3, 5};
    expect(f.setup.LeaderInUse("B") && f.setup.LeaderInUse("A") && f.setup.LeaderInUse("C") &&
           !f.setup.LeaderInUse("D") && !f.setup.LeaderInUse("b"), "direct, symmetric, one-hop matches");
    expect(f.setup.CivilizationInUse("Y") && f.setup.CivilizationInUse("W") &&
           f.setup.CivilizationInUse("Z"), "infer every link and alias for absent name");
    f.rules.links_available = false;
    expect(!f.setup.CivilizationInUse("Y"), "no inferred matches without a query");
    f.rules.links_available = true;
    s.SetCivilizationTypeName("RANDOM");
    expect(!f.setup.CivilizationInUse("X"), "empty name suppresses inference");
    s.SetCivilizationTypeName("W");
    expect(f.setup.CivilizationInUse("W") && f.setup.CivilizationInUse("X") &&
           !f.setup.CivilizationInUse("Y"), "explicit civilization takes priority");
}

void test_picks() {
    Fixture f;
    auto& setup = f.setup;
    auto& selected = f.config.slots[1];
    selected.SetLeaderTypeName("used");
    selected.SetCivilizationTypeName("Y");
    f.config.participants = {1};
    f.rules.duplicate_leaders = {{"used", "alias"}};
    f.rules.duplicate_civilizations = {{"U", "Y"}};
    Pool pool{{"D", "Z"}, {"alias", "A"}, {"X", "U"}, {"B", "A"}, {"A", "A"}, {"C", "Y"}};
    expect(setup.CandidateLeaderInUse(pool[1]) && !setup.CandidateLeaderInUse(pool[2]),
           "leader filter follows aliases independently of civilization");
    auto copy = pool;
    const auto leader = setup.CandidateLeader(copy[2]);
    const auto civilization = setup.CandidateCivilization(copy, 2);
    copy[2] = {"new", "other"};
    expect(leader == "X" && civilization == "U" && !f.gameplay.calls, "independent candidate strings");
    std::uint32_t index = 99;
    expect(setup.PickRandomLeader_DistinctCivilization(pool, index) && index == 4 &&
           f.gameplay.seed == 0xd3dc167e && f.gameplay.calls == 2,
           "sort unique civilizations then draw original eligible indices in pool order");
    f.gameplay.Initialize(0);
    pool = {{"Z", "Y"}, {"A", "Y"}, {"alias", "Y"}, {"A", "U"}};
    index = 99;
    expect(!setup.PickRandomLeader_DistinctCivilization(pool, index) && index == 99 && !f.gameplay.calls,
           "failed civilization pass keeps output and RNG");
    expect(setup.PickRandomLeader_DistinctLeader(pool, index) && index == 3 &&
           f.gameplay.seed == 0xd3dc167e && f.gameplay.calls == 2, "sorted leader, original pair order");
    pool = {{"used", "A"}, {"alias", "B"}};
    expect(!setup.PickRandomLeader_DistinctLeader(pool, index) && index == 3 && f.gameplay.calls == 2,
           "empty distinct leader pass");
    setup.PickRandomLeader(pool, index);
    expect(index == 1 && f.gameplay.seed == 0xa70427df && f.gameplay.calls == 3, "one unrestricted draw");
    setup.PickRandomLeader({}, index);
    expect(index == 0 && f.gameplay.calls == 4, "zero-bound draw and default index");
    expect(setup.PickRandomLeader_DistinctLeader({{"other", "Y"}}, index) &&
           index == 0 && f.gameplay.calls == 6 && !f.map_random.calls, "two singleton draws");
    setup.PickRandomLeader(Pool(65537), index);
    expect(index == 0 && f.gameplay.calls == 7, "weighted bound narrows to 16 bits");
}

void test_defaults() {
    Fixture f;
    GameCore::Configuration::Player::Instance slot;
    f.rules.leaders = {{"first"}, {"Z"}, {"A"}};
    f.rules.civilizations = {{"Y", major}, {"X", Simulation::Religion::minor_level}};
    f.rules.civilization_leaders = {{"Z", "X"}, {"A", "X"}, {"Z", "Y"}};
    auto& x = f.rules.civilizations[1];
    x.description = "Long X";
    x.short_description = "Short X";
    x.adjective = "Xian";
    f.config.historical_agendas["Z"] = "AGENDA_Z";
    f.config.leader_display_names[MakeHash("Z")] = "Leader Z";
    slot.color = 19;
    slot.short_description = "Custom";
    slot.SetCivilizationTypeName("UNDEFINED");
    slot.SetLeaderTypeName("Z");
    expect(f.setup.SetCivilizationDefaults(slot) && slot.civilization_name == "X" &&
           slot.level == Simulation::Religion::minor_level, "infer first linked civilization and update level");
    expect(slot.description == "Long X" && slot.short_description == "Custom" &&
           slot.civilization_adjective == "Xian" && slot.color == none &&
           slot.display_name == "Leader Z" && slot.agenda_name == "AGENDA_Z", "fill missing defaults only");
    slot.SetLeaderTypeName(nullptr);
    f.setup.SetCivilizationDefaults(slot);
    expect(slot.leader_name == "A", "lexically first leader for fixed civilization");
    slot.SetCivilizationTypeName("RANDOM");
    f.setup.SetCivilizationDefaults(slot);
    expect(slot.leader == none && slot.leader_name == "" && slot.display_name.empty() &&
           slot.agenda == none, "random civilization clears leader and agenda");
    slot.SetLeaderTypeName("unknown");
    slot.SetCivilizationTypeName("UNDEFINED");
    f.setup.SetCivilizationDefaults(slot);
    expect(!slot.leader && !slot.leader_name, "no civilization for unknown leader");
    slot.level = major;
    slot.SetCivilizationTypeName("absent");
    f.setup.SetCivilizationDefaults(slot);
    expect(slot.leader_name == "first" && slot.level == major, "major fallback definition zero");
}

void test_live_defaults() {
    using namespace GameCore::Definition;
    using Globals = GameCore::Context::Globals;
    struct RestoreContext {
        decltype(Globals::ms_pkCurrentContext) previous = Globals::ms_pkCurrentContext;
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto database = [](const char* sql) {
        sqlite3* raw = nullptr;
        expect(sqlite3_open(":memory:", &raw) == 0, "open player fixture");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        expect(sqlite3_exec(raw, sql, nullptr, nullptr, nullptr) == 0, "prepare player fixture");
        return db;
    };
    auto gameplay = database(R"(
        CREATE TABLE CivilizationLeaders(CivilizationType, LeaderType);
        INSERT INTO CivilizationLeaders VALUES ('X','Z'), ('B','Z'), ('X','A');
        CREATE TABLE HistoricalAgendas(LeaderType, AgendaType);
        INSERT INTO HistoricalAgendas VALUES ('Z','FIRST'), ('Z','SECOND');
        PRAGMA query_only=ON;
    )");
    auto map = database(R"(
        CREATE TABLE Players(ID, CivilizationType, LeaderType, CivilizationLevelType,
                             AgendaType, Status, Handicap, StartingPosition, Color, Initialized);
        INSERT INTO Players VALUES
            (0,'UNDEFINED','Z','OLD','MAP_AGENDA','AI',NULL,NULL,'MAP_COLOR',1),
            (1,'X','UNDEFINED','OLD',NULL,'AI',NULL,NULL,NULL,1),
            (2,'RANDOM','Z','OLD',NULL,'AI',NULL,NULL,NULL,1);
        CREATE TABLE PlayerAttributes(ID, Type, Name, Value);
        INSERT INTO PlayerAttributes VALUES (0,'Era','ERA_MAP',NULL);
        PRAGMA query_only=ON;
    )");
    Test::DefinitionContext live;
    live.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(gameplay.get());
    auto& repo = live.context.m_pkDefinitions = std::make_unique<Repository>();
    auto civ = std::make_unique<Civilization>();
    civ->SetCivilizationType("X");
    civ->SetStartingCivilizationLevelType("LEVEL_X");
    civ->SetDescription("Long X");
    civ->SetName("Short X");
    civ->SetAdjective("Xian");
    const_cast<CivilizationCollection&>(repo->GetCivilizationDefinitions()).push_back(std::move(civ));
    auto& leaders = const_cast<LeaderCollection&>(repo->GetLeaderDefinitions());
    for (const char* name : {"Z", "A"}) {
        auto row = std::make_unique<Leader>();
        row->SetLeaderType(name);
        row->SetName(name);
        row->SetCollectionIndex(leaders.size());
        leaders.push_back(std::move(row));
    }

    GameCore::Configuration::Player::Instance slot;
    slot.SetCivilizationTypeName("UNDEFINED");
    slot.SetLeaderTypeName("Z");
    slot.SetCivilizationShortDescription("Custom");
    slot.SetColor(17);
    expect(slot.SetCivilizationDefaults() && slot.civilization_name == "X" && slot.color == none &&
           slot.description == "Long X" && slot.short_description == "Custom" &&
           slot.civilization_adjective == "Xian" && slot.display_name == "Z" &&
           slot.agenda_name == "FIRST", "first linked civilization and agenda, preserve custom text");
    slot.SetLeaderName("Custom leader");
    slot.SetLeaderTypeName("A");
    expect(slot.SetLeaderDefaults() && slot.display_name == "Custom leader" && slot.agenda == none,
           "missing historical agenda clears the prior value");
    slot.SetCivilizationTypeName("UNDEFINED");
    slot.SetLeaderTypeName("UNKNOWN");
    expect(slot.SetCivilizationDefaults() && !slot.civilization && !slot.leader && !slot.leader_name &&
           slot.display_name.empty(), "no link leaves undefined civilization and clears leader");
    slot.SetCivilizationTypeName("UNLINKED");
    slot.level = major;
    expect(slot.SetCivilizationDefaults() && slot.leader_name == "Z", "major fallback uses leader index zero");

    Database::SQLiteConnection db(map.get());
    const auto& slots = live.config.slots;
    expect(GameCore::WorldBuilder::Player::Serializer::ReadConfiguration(&db, live.config) &&
           slots[0].civilization_name == "X" && slots[0].level == MakeHash("LEVEL_X") &&
           slots[0].agenda_name == "MAP_AGENDA" && slots[0].color == MakeHash("MAP_COLOR") &&
           slots[1].leader_name == "A" && slots[1].display_name == "A" &&
           slots[2].leader == none && slots[2].leader_name == "" && !live.gameplay.calls,
           "map overrides after defaults, sorted leader lookup and random civilization reset");
    auto& reused = live.config.slots[0];
    reused.SetCivilizationShortDescription("Stale");
    reused.SetLeaderName("Stale");
    reused.variants.SetVariant(MakeHash("LEADER_DESCRIPTION"), "Stale");
    reused.SetStartingEraTypeName("ERA_STALE");
    expect(GameCore::WorldBuilder::Player::Serializer::ReadConfiguration(&db, live.config) &&
           reused.short_description == "Short X" && reused.display_name == "Z" &&
           !reused.variants.contains(MakeHash("LEADER_DESCRIPTION")) &&
           reused.agenda_name == "MAP_AGENDA" && reused.starting_era_name == "ERA_MAP" &&
           !live.gameplay.calls, "reset precedes live defaults, map agenda and era on repeated reads");
}

void test_custom() {
    Fixture f;
    auto& setup = f.setup;
    auto& s = f.config.slots[1];
    Pool all{{"A", "X"}, {"B", "Y"}};
    expect(setup.ResolveRandomLeaderForPlayerFromCustomPool(1, all, 99), "non-major bypass");
    s.level = major;
    s.SetLeaderTypeName("RANDOM_POOL1");
    expect(!setup.ResolveRandomLeaderForPlayerFromCustomPool(1, all, 99) &&
           !setup.ResolveRandomLeaderForPlayerFromCustomPool(1, all, random_pool1),
           "unknown or missing custom pool");
    f.config.leader_pools[random_pool1] = {"A"};
    f.config.leader_pools[random_pool2] = {"B"};
    auto& other = f.config.slots[0];
    other.SetLeaderTypeName("B");
    f.config.participants = {0, 1};
    expect(!setup.ResolveRandomLeaderForPlayerFromCustomPool(1, all, random_pool1) &&
           !f.gameplay.calls && s.leader_pool == random_pool1, "missing duplicate flag refuses reuse");
    f.config.no_duplicate_leaders = false;
    expect(setup.ResolveRandomLeaderForPlayerFromCustomPool(1, all, random_pool1) &&
           s.leader_name == "B" && s.civilization_name == "Y" && !s.leader_pool &&
           f.gameplay.calls == 1, "explicitly permit reuse from exclusion-filtered pool");
    s.SetLeaderTypeName("RANDOM_POOL2");
    expect(setup.ResolveRandomLeaderForPlayer(1, all) && s.leader_name == "A" &&
           f.gameplay.calls == 3, "custom success ends resolution");
    s.SetLeaderTypeName("RANDOM_POOL1");
    f.config.no_duplicate_leaders = true;
    expect(setup.ResolveRandomLeaderForPlayer(1, all) && s.leader_name == "A" &&
           f.gameplay.calls == 5, "exhausted custom pool retries the ordinary pool");

    other.SetCivilizationTypeName("X");
    s.SetLeaderTypeName("RANDOM_POOL1");
    f.config.leader_pools[random_pool1].clear();
    expect(setup.ResolveRandomLeaderForPlayerFromCustomPool(1, all, random_pool1) &&
           s.leader_name == "A" && f.gameplay.calls == 7, "empty exclusion list permits distinct leader");
    s.SetLeaderTypeName("RANDOM");
    expect(setup.ResolveRandomLeaderForPlayer(1, {{"B", "Y"}}) && s.leader_name == "B" &&
           f.gameplay.calls == 8, "ordinary resolver ultimately allows duplicate leaders");
    s.SetLeaderTypeName("RANDOM_POOL2");
    f.config.no_duplicate_leaders = false;
    bool failed = false;
    try { setup.ResolveRandomLeaderForPlayerFromCustomPool(1, {{"B", "Y"}}, random_pool2); }
    catch (const std::logic_error&) { failed = true; }
    expect(failed && f.gameplay.calls == 9 && s.leader_pool == random_pool2 && s.leader == none,
           "empty filtered pool consumes a draw and fails before assigning");
}

void test_resolution() {
    Fixture f;
    auto& s = f.config.slots[0];
    auto& setup = f.setup;
    f.rules.leaders = {{"L"}};
    f.rules.civilizations = {{"C", major}, {"D", major}};
    f.rules.civilization_leaders = {{"L", "C"}, {"specific", "D"}};
    expect(setup.ResolveRandomLeaderForPlayer(0, {}), "non-major has no leader work");
    s.level = major;
    s.SetLeaderTypeName("UNDEFINED");
    expect(setup.ResolveRandomLeaderForPlayer(0, {}) && !f.gameplay.calls, "zero ID skips random choice");
    s.leader = MakeHash("RANDOM");
    s.leader_values = "C::specific";
    expect(setup.ResolveRandomLeaderForPlayer(0, {}) && s.leader_name == "specific" &&
           s.civilization_name == "D" && f.gameplay.calls == 2, "specific list can override global pool");
    expect(setup.ResolveRandomLeader(0) && f.gameplay.calls == 2, "keep resolved player");
    s.SetLeaderTypeName("RANDOM");
    s.leader_values = "unknown";
    expect(setup.ResolveRandomLeader(0) && s.leader_name == "L" && s.civilization_name == "C" &&
           f.gameplay.calls == 4, "single-player call builds and falls back to complete pool");
    s.SetLeaderTypeName("RANDOM");
    bool failed = false;
    try { setup.ResolveRandomLeaderForPlayer(0, {}); }
    catch (const std::logic_error&) { failed = true; }
    expect(failed && s.leader == none && f.gameplay.calls == 5, "empty pool fails after draw");
}

void minors(LeaderRules& r) {
    r.leaders = {{"L1"}, {"L2"}, {"L3"}};
    r.civilizations = {{"major", major}, {"one", Simulation::Religion::minor_level}, {"two", Simulation::Religion::minor_level},
                       {"three", Simulation::Religion::minor_level}, {"blocked", Simulation::Religion::minor_level, false}};
    r.civilization_leaders = {{"L1", "one"}, {"L2", "two"}, {"L3", "three"}};
}

void test_possible_city_states() {
    Fixture f;
    expect(f.setup.ExcludedCityState({0, 3}, 3) && !f.setup.ExcludedCityState({0, 3}, 1) &&
           !f.setup.ExcludedCityState({}, 0), "city-state index membership");
    auto& r = f.rules;
    minors(r);
    Indices out{5, 5};
    f.setup.GetPossibleCityStates(out);
    expect(out == Indices{1, 2, 3}, "no map starts uses allowed minors");
    r.map_city_states = {"unknown", "three", "three", "blocked"};
    r.serialized_starts.leaders = {{9, "L2"}, {10, "unknown"}};
    r.serialized_starts.civilizations = {{9, "one"}, {10, "major"}};
    f.setup.GetPossibleCityStates(out);
    expect(out == Indices{2, 3, 4}, "serialized leader wins plot collision, sorted unique union");
    r.targeted_map = true;
    r.configuration_starts.civilizations = {{9, "one"}, {6, "two"}};
    r.gameplay_starts.cleared = {6};
    r.gameplay_starts.leaders = {{7, "L2"}};
    r.gameplay_starts.civilizations = {{7, "one"}};
    f.setup.GetPossibleCityStates(out);
    expect(out == Indices{1, 3}, "target filtering, configuration override and gameplay clear and overwrite");
    r.gameplay_starts.civilizations = {{7, "blocked"}};
    f.config.exclude_city_states = {"one", "three", "unknown"};
    f.setup.GetPossibleCityStates(out);
    expect(out == Indices{4}, "map overrides bypass serialized target filter");
    f.config.exclude_city_states.push_back("blocked");
    f.setup.GetPossibleCityStates(out);
    expect(out.empty(), "no second fallback after exclusions");
}

void test_shuffle() {
    GameCore::Random stream;
    stream.Initialize(1);
    Utility::ShuffleArray(nullptr, -1, stream);
    Utility::ShuffleArray(nullptr, 0, stream);
    expect(!stream.calls && stream.seed == 1, "nonpositive signed counts skip the stream");
    Indices large(65536);
    large.front() = 0xffffffff;
    Utility::ShuffleArray(large.data(), 65536, stream);
    expect(large.front() == 0xffffffff && stream.calls == 65536 && stream.seed == 14090241u,
           "first bound wraps to zero and last bound is one, both consume draws");

    Fixture f;
    minors(f.rules);
    Indices out{1, 2, 3};
    LeaderSetup::ShuffleArray(out, f.gameplay);
    expect(out == Indices{1, 3, 2} && f.gameplay.seed == 0xa70427df && f.gameplay.calls == 3,
           "forward suffix shuffle draws through last element");
    out.clear();
    LeaderSetup::ShuffleArray(out, f.gameplay);
    expect(out.empty() && f.gameplay.calls == 3, "empty shuffle");
    f.config.slots[1] = GameCore::Configuration::Player::Instance{5, MakeHash("one"), none, Simulation::Religion::minor_level};
    f.config.slots[2] = GameCore::Configuration::Player::Instance{2, MakeHash("two"), none, Simulation::Religion::minor_level};
    f.config.slots[3] = GameCore::Configuration::Player::Instance{3, MakeHash("three"), none, major};
    f.game.game_attached = false;
    f.setup.GetShuffledAvailableCityStates(out);
    expect(out == Indices{2, 3} && f.gameplay.calls == 3, "remove only in-use minor IDs, no game no shuffle");
    f.game.game_attached = true;
    f.setup.GetShuffledAvailableCityStates(out);
    expect(out == Indices{3, 2} && f.gameplay.calls == 5 && f.gameplay.seed == 0x0daa96f5,
           "shuffle after filtering");
}

void test_add_city_states() {
    Fixture f;
    minors(f.rules);
    auto& c = f.config;
    c.slots[0].status = 0;
    c.slots[1].team = 5;
    c.slots[2].status = 4;
    f.setup.AddCityStates(1);
    expect(c.participants == std::vector<Id>{1} && c.slots[1].civilization_name == "one" &&
           c.slots[1].team == -1 && c.slots[1].leader_name == "L1" && c.slots[1].IsHidden() &&
           c.slots[3].status == 5 && c.slots[3].civilization_name == "three" &&
           c.slots[4].status == 5 && c.slots[4].civilization_name == "two" &&
           c.slots[4].hidden && !c.slots[4].IsHidden() && f.gameplay.calls == 3,
           "populate all candidates, use remaining slots as reserves");
    f.setup.AddCityStates(2);
    expect(f.gameplay.calls == 3 && c.slots[5].status == 2, "reserve slots exclude their types");
}

void test_random_city_states() {
    Fixture f;
    minors(f.rules);
    auto& c = f.config;
    c.slots[0] = GameCore::Configuration::Player::Instance{1, MakeHash("two"), none, Simulation::Religion::minor_level};
    c.slots[1] = GameCore::Configuration::Player::Instance{5, none, none, Simulation::Religion::minor_level, 6};
    c.slots[2] = GameCore::Configuration::Player::Instance{0, MakeHash("RANDOM"), none, Simulation::Religion::minor_level};
    c.slots[3] = GameCore::Configuration::Player::Instance{3, none, none, Simulation::Religion::minor_level};
    c.slots[4] = GameCore::Configuration::Player::Instance{1, 0, none, Simulation::Religion::minor_level};
    expect(f.setup.RandomCityStates() && f.gameplay.calls == 2 && c.slots[1].team == 6 &&
           c.slots[1].leader_name == "L1" && c.slots[2].leader_name == "L3" && c.slots[2].IsHidden() &&
           c.slots[3].status == 2 && !c.slots[4].civilization && c.participants == std::vector<Id>{0, 1, 2, 4},
           "random minor assignment preserves team, closes overflow and skips zero ID");
}

void test_city_state_count() {
    Fixture f;
    minors(f.rules);
    auto& c = f.config;
    c.slots[0].status = 3;
    c.slots[1].status = 3;
    c.slots[1].hidden = true;
    c.world_builder = true;
    expect(f.setup.CITY_STATE_COUNT() && !f.gameplay.calls, "editor bypass");
    c.world_builder = false;
    c.EditMapConfiguration().SetWorldBuilder(true);
    expect(f.setup.CITY_STATE_COUNT() && !f.gameplay.calls, "serialized map defaults to zero");
    c.EditMapConfiguration().SetWorldBuilder(false);
    expect(f.setup.CITY_STATE_COUNT() && c.slots[2].status == 1 && c.slots[3].status == 5 &&
           f.gameplay.calls == 3, "truncate one and a half times visible participation");
    c.city_state_count = 3;
    c.slots[2].status = c.slots[3].status = 2;
    expect(f.setup.CITY_STATE_COUNT() && c.slots[2].status == 2 && f.gameplay.calls == 3,
           "single reserve suppresses automatic allocation");
}

void test_global_slots() {
    Fixture f;
    auto& c = f.config;
    expect(f.setup.NO_BARBARIANS() && f.setup.FREE_CITIES() && c.participants.empty(),
           "missing definitions leave roster alone");
    f.rules.civilizations = {{"CIVILIZATION_BARBARIAN", barbarian}, {"CIVILIZATION_FREE_CITIES", free_cities}};
    f.rules.civilizations[0].adjective = "Barbarian";
    f.rules.civilizations[1].adjective = "Ignored";
    f.rules.civilizations[1].description = "Free Cities";
    c.no_barbarians = true;
    c.slots[63].status = 4;
    expect(f.setup.NO_BARBARIANS() && c.slots[62].level == barbarian && c.slots[62].IsHidden() &&
           c.slots[62].GetLeaderTypeID() == 0, "barbarians skip observer and leave leader unset");
    expect(f.setup.FREE_CITIES() && c.slots[61].level == free_cities && c.slots[61].IsHidden() &&
           c.slots[61].leader_name == "LEADER_FREE_CITIES", "free cities configure leader explicitly");
    expect(c.slots[62].agenda_name == "NO_BARBARIAN_TRIBES" &&
           c.slots[62].civilization_adjective == "Barbarian" && c.slots[61].agenda == none &&
           c.slots[61].description == "Free Cities" && c.slots[61].civilization_adjective.empty(),
           "special slots use independent option flags and adjective handling");
    Fixture other;
    other.rules = f.rules;
    other.config.no_free_cities = true;
    expect(other.setup.FREE_CITIES() && other.setup.NO_BARBARIANS() &&
           other.config.slots[63].agenda_name == "NO_FREE_CITIES" &&
           other.config.slots[62].agenda == none, "inverse hidden player flags");
    expect(f.setup.FREE_CITIES() && f.setup.NO_BARBARIANS() && c.participants == std::vector<Id>{61, 62},
           "do not duplicate existing special participants");
}

void test_dependent_values() {
    Fixture f;
    auto& c = f.config;
    minors(f.rules);
    c.start_era = 0x1111;
    c.start_eras = {{0x1111, -2000}};
    c.turn_from_date = [&](Hash, Id year, Id month, Hash, Hash) {
        expect(c.start_year == year && year == -2000 && month == 0, "write year before start turn");
        return 99;
    };
    c.slots[1] = GameCore::Configuration::Player::Instance{3, 0, none, major, 1};
    c.slots[1].SetLeaderTypeName("L1");
    c.game_mode = 0xe9685ee7;
    c.handicap = 0x9999;
    c.city_state_count = 1;
    expect(f.setup.ResolveDependentValues() && c.resolved_start_turn == 99 &&
           c.slots[1].civilization_name == "one" && c.slots[1].IsMinor() &&
           c.slots[1].handicap == 0x9999 && c.slots[0].handicap == 0x9999 && !f.gameplay.calls,
           "participant defaults precede automatic slots, single-player handicap covers every slot");
}

void test_startup() {
    Fixture f;
    auto& c = f.config;
    auto& r = f.rules;
    minors(r);
    r.leaders.push_back({"A"});
    r.leaders.push_back({"B"});
    r.civilizations.push_back({"X", major});
    r.civilizations.push_back({"Y", major});
    r.civilizations.push_back({"CIVILIZATION_BARBARIAN", barbarian});
    r.civilizations.push_back({"CIVILIZATION_FREE_CITIES", free_cities});
    r.civilization_leaders.emplace_back("B", "Y");
    r.civilization_leaders.emplace_back("A", "X");
    c.slots[0] = GameCore::Configuration::Player::Instance{3, none, none, major, 8};
    c.slots[1] = GameCore::Configuration::Player::Instance{3, none, none, major, 8};
    c.slots[0].SetLeaderTypeName("RANDOM_POOL1");
    c.leader_pools[random_pool1] = {"B"};
    c.UpdatePlayerLists();
    const auto resolution = f.setup.Resolution();
    expect(f.game.ResolveRandomValues(resolution) && c.slots[0].leader_name == "A" &&
           c.slots[1].leader_name == "B" && f.gameplay.calls == 7,
           "two leader pairs see prior writes, then city-state shuffle even without random slots");
    c.city_state_count = 2;
    c.handicap = 0x9999;
    expect(f.setup.ResolveDependentValues() && c.slots[0].handicap == none && c.slots[2].team == 0 &&
           c.slots[3].team == 1 && c.slots[4].status == 5 && c.slots[4].team == -1 &&
           c.slots[2].civilization_name == "three" && c.slots[3].civilization_name == "one" &&
           c.slots[4].civilization_name == "two" && c.slots[62].team == 2 && c.slots[63].team == 3 &&
           f.gameplay.calls == 10 && f.gameplay.seed == 0x20da7756 && !f.map_random.calls,
           "dependent pass allocates special players and city-states before filling teams");
    f.game.InitializePlayerManager();
    f.game.InitializePlayers();
    expect(f.game.lists.majors == std::vector<Id>{0, 1} && f.game.lists.minors == std::vector<Id>{2, 3} &&
           f.game.lists.free == std::vector<Id>{62} && f.game.lists.barbarians == std::vector<Id>{63} &&
           f.game.lists.teams.at(GameCore::TeamTypes(8)) == GameCore::Player::List{&f.game.players[0], &f.game.players[1]} && f.gameplay.calls == 10,
           "resolved choices feed actual startup roster");
}

} // namespace

int main() {
    try {
        test_setup_records();
        test_enabled_mods();
        test_names();
        test_slots();
        test_teams();
        test_team_pairs();
        test_pool();
        test_in_use();
        test_picks();
        test_defaults();
        test_live_defaults();
        test_custom();
        test_resolution();
        test_possible_city_states();
        test_shuffle();
        test_add_city_states();
        test_random_city_states();
        test_city_state_count();
        test_global_slots();
        test_dependent_values();
        test_startup();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
