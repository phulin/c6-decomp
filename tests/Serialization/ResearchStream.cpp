#include "GameCore/Player/CultureRows.hpp"
#include "ResearchFixture.hpp"
#include "Serialization/CultureStream.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/ResearchStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using Simulation::Test::CultureRows::BuildingFavor;
using Simulation::Test::CultureRows::Location;
using Simulation::Test::CultureRows::PolicyFavor;
using Simulation::Test::CultureRows::TourismFavor;
using Simulation::Test::CultureRows::Trigger;
using Simulation::Test::CultureRows::Unlock;
using namespace Simulation;
using namespace Simulation::Research::Stream;
using MessageStream::Write;
using MessageStream::Read;
using Int = std::int32_t;
using IDs = std::vector<Int>;

void expect(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void technology() {
    GameCore::Game::Techs source, game;
    source.definitions = {{1}, {2}, {3}};
    source.definitions[0].hash = 0xa1234567;
    source.definitions[1].hash = 102;
    source.definitions[2].hash = 103;
    game.definitions = {source.definitions[2], source.definitions[0], {4}};
    game.definitions.back().hash = 104;
    Simulation::Test::SetResearchNodes(game, {{0}, {1}, {2}});
    GameCore::Player::Techs saved(source), loaded(game);
    saved.queue = {2, 0, 1, 2, 2};
    saved.acquired = {true, false, false};
    saved.boost_triggered = {false, true, true};
    saved.progress_q8 = {-23, 41, 601};
    saved.overflow_q8 = 4;
    saved.science_rate_change_q8 = 179;
    saved.modified_boost = 13;
    saved.free_boosts_on_new_era = 5;
    saved.repeated = 2;
    saved.free_boost_wonder_era = -1;
    std::stringstream fields;
    WriteTechQueue(fields, source, saved.queue);
    expect(WriteTechFlags(fields, source, saved.boost_triggered) &&
           WriteTechProgress(fields, source, saved.progress_q8), "write tech fields");
    ReadTechQueue(fields, game, loaded.queue);
    expect(ReadTechFlags(fields, game, loaded.boost_triggered) &&
           ReadTechProgress(fields, game, loaded.progress_q8) &&
           loaded.queue == IDs{0, 1, -1, 0, 0} && loaded.boost_triggered == std::vector<bool>{true, false, false} &&
           loaded.progress_q8 == IDs{601, -23, 0}, "tech arrays skip missing hashes and queues retain holes");

    std::stringstream data;
    WritePlayerTechs(data, source, saved);
    GameCore::Player::Techs copy(source);
    ReadPlayerTechs(data, source, copy);
    expect(copy == saved, "technology fields round trip");
    data.seekg(0);
    loaded.acquired.assign(6, true);
    loaded.archive_id = 99;
    ReadPlayerTechs(data, game, loaded);
    expect(loaded.archive_id == 99 && loaded.acquired == std::vector<bool>{false, true, false} &&
           loaded.HasBoostBeenTriggered(game, 0), "technology reset remaps without replacing bindings");
    game.boosts = {{0, 100}, {2, 50}};
    loaded.TriggerBoost(game, 0);
    loaded.TriggerBoost(game, 2);
    expect(loaded.progress_q8 == IDs{601, -23, 512} && loaded.boost_triggered[2],
           "saved Eureka suppresses a duplicate, new boost updates live progress");
    loaded.DoResearch(game, Research::ScienceInputs{});
    expect(loaded.acquired[0] && loaded.overflow_q8 == 16 && loaded.progress_q8[0] == 0 &&
           loaded.queue == IDs{-1, 0, 0}, "loaded science, overflow and progress finish the front and prune");

    std::stringstream old;
    for (Int x : {1, 17}) Write(old, x);
    Int completed;
    ReadTreeManagement(old, completed);
    expect(completed == 17, "historical tree management");
    for (Int version = 1; version <= 5; ++version) {
        std::stringstream wire;
        for (Int x : {version, 0, 12, -42}) Write(wire, x);
        if (version >= 3) Write(wire, 3);
        for (Int x : {0, 0, 2, 103, 42, 103, 17}) Write(wire, x);
        if (version >= 2) Write(wire, 8);
        if (version <= 4) { Write(wire, 1); Write(wire, 56); }
        if (version >= 4) Write(wire, 9);
        Write(wire, 37);
        ReadPlayerTechs(wire, game, loaded);
        expect(loaded.queue.empty() && loaded.modified_boost == (version >= 3 ? 3 : 0) &&
               loaded.free_boosts_on_new_era == (version >= 2 ? 8 : 0) &&
               loaded.repeated == (version >= 4 ? 9 : 0) && loaded.free_boost_wonder_era == 0 &&
               loaded.progress_q8 == IDs{17, 0, 0} && wire.peek() == 37, "historical technology alignment");
    }
}

void graph() {
    GameCore::Game::Culture game;
    game.definitions = {{3}, {5}};
    game.definitions[0].hash = 300;
    game.definitions[1].hash = 400;
    Simulation::Test::SetResearchNodes(game, {{1, false, 513, {0, 0, 9}}, {0}, {9}});
    game.iteration = {GameCore::CivicTypes{9}, GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
    expect(HashToIndex(game, 400) == 1 && HashToIndex(game, 1) == 1 && HashToIndex(game, 7) == -1 &&
           IndexToHash(game, 0) == 300 && IndexToHash(game, 400) == 400 && IndexToHash(game, 91) == UINT32_MAX,
           "civic lookup by hash and index");
    std::stringstream fields;
    WriteCivic(fields, game, 1);
    WriteCivicNode(fields, game, game.nodes.front());
    Int civic;
    GameCore::Game::CivicNode node;
    ReadCivic(fields, game, civic);
    ReadCivicNode(fields, game, node);
    expect(civic == 1 && node.m_eType == GameCore::CivicTypes{1} && !node.m_bActive && node.m_xCost.raw == 513 &&
           node.m_vPrereqs == GameCore::Game::CivicList{GameCore::CivicTypes{0}, GameCore::CivicTypes{0}, GameCore::CivicTypes{-1}}, "node keeps missing prerequisites until game validation");
    Write(fields, 5);
    Write(fields, 300);
    Write(fields, true);
    Write(fields, 0);
    ReadCivicNode(fields, game, node);
    expect(node.m_bActive && node.m_eType == GameCore::CivicTypes{0} && node.m_xCost.raw == -256 && node.m_vPrereqs.empty(),
           "v5 uses definition cost");

    GameCore::Random random;
    Relics::Rules rules;
    Relics::Culture works{random, rules};
    game.works = &works;
    const std::array<std::uint32_t, 2> hashes{73, 84};
    auto& work = works.works.emplace_back(1, 17, "A name", 56);
    WriteGreatWork(fields, hashes, work);
    GameCore::Game::GreatWork copy;
    ReadGreatWork(fields, hashes, copy);
    expect(copy.type == 1 && copy.player == 17 && copy.name == "A name" && copy.turn == 56,
           "Great Work key, owner, turn, and counted text");
    for (Int x : {3, 73, 84, 19, 36, 0}) Write(fields, x);
    ReadGreatWork(fields, hashes, copy);
    expect(copy.type == 0 && copy.player == 19 && copy.turn == 36 && copy.name == "A name",
           "v3 consumes redundant type, empty text leaves old string");
    std::vector<std::uint32_t> old_hashes(166);
    old_hashes.back() = 900;
    for (Int x : {1, 900, 63, -9, 0}) Write(fields, x);
    ReadGreatWork(fields, old_hashes, copy);
    expect(copy.type == 151 && copy.player == 63, "v1 shifts types above 164");

    std::stringstream data;
    WriteCulture(data, game, hashes);
    works.works.clear();
    std::swap(game.definitions[0], game.definitions[1]);
    ReadCulture(data, game, hashes);
    expect(game.nodes.size() == 2 && game.nodes[0].m_eType == GameCore::CivicTypes{0} && game.nodes[0].m_vPrereqs == GameCore::Game::CivicList{GameCore::CivicTypes{1}, GameCore::CivicTypes{1}} &&
           game.iteration == GameCore::Game::CivicList{GameCore::CivicTypes{1}, GameCore::CivicTypes{0}} && works.works.size() == 1 && works.works.front().name == "A name" &&
           random.calls == 0, "game load validates civic hashes and restores work storage without draws");
    Write(data, 4);
    Write(data, 0);
    ReadCulture(data, game);
    expect(game.nodes.empty() && game.iteration.empty() && works.works.empty(), "pre-graph load clears old state");
}

struct Fixture {
    GameCore::Game::Culture game;
    Policies::Rules rules;
    std::array<std::uint32_t, 2> keys{600, 700};
    CultureCatalog defs{game, rules, keys, keys, keys, keys, keys};

    Fixture() {
        game.definitions = {{10}, {2}};
        game.definitions[0].hash = 401;
        game.definitions[1].hash = 402;
        Simulation::Test::SetResearchNodes(game, {{0}, {1}});
        game.great_work_object_types = {0, 1};
        rules.policies.resize(2);
        rules.governments.resize(2);
        rules.governments_by_tier.resize(2);
        for (auto i : {0, 1}) {
            rules.policies[i].hash = 800 + i;
            rules.governments[i].hash = 900 + i;
        }
    }
};

void culture_fields() {
    Fixture f;
    auto& game = f.game;
    auto& rules = f.rules;
    std::stringstream wire;
    WriteCivicQueue(wire, game, IDs{1, 0, 1, 9});
    expect(WriteCivicFlags(wire, game, {true, false}) && WriteCivicProgress(wire, game, {97, -39}),
           "write civic state");
    game.definitions[1].hash = 403;
    IDs queue, progress{0, 11};
    std::vector<bool> flags{false, true};
    ReadCivicQueue(wire, game, queue);
    expect(ReadCivicFlags(wire, game, flags) && ReadCivicProgress(wire, game, progress) &&
           queue == IDs{-1, 0, -1, -1} && flags[0] && flags[1] && progress == IDs{97, 11},
           "unknown civic values consumed, untouched destination preserved");

    Policies::Slot slot;
    WriteSlot(wire, rules, {5, 1});
    ReadSlot(wire, rules, slot);
    expect(slot == Policies::Slot{5, 1}, "policy slot fields");
    std::array slots{slot, Policies::Slot{1, 0}};
    expect(WriteSlots(wire, rules, slots), "write slot array");
    slot = {};
    expect(ReadSlots(wire, rules, {&slot, 1}) == 2 && slot == slots.front(), "consume excess slots");
    Policies::SlotReplacement replacement{};
    Policies::SlotModifier modifier{};
    WriteReplacement(wire, {2, 3, true});
    WriteSlotModifier(wire, rules, {1, 6, -1});
    ReadReplacement(wire, replacement);
    ReadSlotModifier(wire, rules, modifier);
    expect(replacement.from == 2 && replacement.to == 3 && replacement.all && modifier.government == 1 &&
           modifier.type == 6 && modifier.delta == -1, "policy slot changes");
    for (Int x : {26, 1, 9}) Write(wire, x);
    ReadReplacement(wire, replacement);
    expect(!replacement.all && replacement.to == 9, "legacy single replacement");
    GameCore::Player::TouristCount tourists;
    WriteTourists(wire, {GameCore::PlayerTypes(17), 22});
    ReadTourists(wire, tourists);
    expect(tourists == GameCore::Player::TouristCount{GameCore::PlayerTypes(17), 22}, "individual tourist count");
    auto location = Location(51, 39);
    location.m_aTouristCounts = {{GameCore::PlayerTypes(22), 4}, {GameCore::PlayerTypes(3), 5},
                                {GameCore::PlayerTypes(7), 10}};
    auto restored = Location(9, 2, 1);
    std::stringstream encoded, expected;
    WriteLocation(encoded, location);
    for (Int value : {51, 39, 3, 22, 4, 3, 5, 7, 10}) Write(expected, value);
    expect(encoded.str() == expected.str(), "plot and tourism precede the ordered player/count list");
    ReadLocation(encoded, restored);
    expect(location == restored, "tourism location preserves per-player counts");
    WriteLocation(encoded, Location(1, 2));
    ReadLocation(encoded, restored);
    expect(restored == Location(1, 2), "empty count list replaces prior players");

    auto trigger = Trigger(1, 0, 1, false);
    GameCore::Player::CultureBombTrigger saved;
    WriteTrigger(wire, f.defs, trigger);
    ReadTrigger(wire, f.defs, saved);
    expect(saved == trigger, "trigger flags");
    for (Int x : {43, -1, 700, 600}) Write(wire, x);
    ReadTrigger(wire, f.defs, saved);
    expect(saved == Trigger(-1, 1, 0, true), "older trigger captures owned tiles");
    WriteUnlock(wire, f.defs, Unlock(1, 0));
    WriteTourismFavor(wire, TourismFavor(120, 5));
    WritePolicyFavor(wire, rules, PolicyFavor(0, 13));
    WriteBuildingFavor(wire, f.keys, BuildingFavor(1, -4));
    std::swap(f.keys[0], f.keys[1]);
    std::swap(rules.policies[0], rules.policies[1]);
    GameCore::Player::FeatureUnlock unlock;
    GameCore::Player::TourismIntoFavor conversion;
    GameCore::Player::PolicyFavor policy;
    GameCore::Player::BuildingFavor building;
    ReadUnlock(wire, f.defs, unlock);
    expect(unlock == Unlock(0, 0), "feature unlock hash");
    ReadTourismFavor(wire, conversion);
    expect(conversion == TourismFavor(120, 5), "tourism favor rate");
    ReadPolicyFavor(wire, rules, policy);
    expect(policy == PolicyFavor(1, 13), "policy favor hash");
    ReadBuildingFavor(wire, f.keys, building);
    expect(building == BuildingFavor(0, -4), "building favor hash");
    GameCore::Player::GreatWorkObjectTourismModifier tourism, result;
    tourism.type = 47;
    tourism.modifier = -12;
    tourism.no_tourism = true;
    WriteTourismModifier(wire, tourism);
    ReadTourismModifier(wire, result);
    expect(result == tourism && wire.peek() == EOF, "tourism modifier stores raw object index");
}

void player_culture() {
    Fixture f;
    GameCore::Player::Culture p(f.game), loaded(f.game);
    Policies::PlayerPolicies state(f.rules), after(f.rules);
    p.acquired = {true, false};
    p.boost_triggered = {false, true};
    p.progress_q8 = {0, 440};
    p.queue = {1, 0};
    p.overflow_q8 = 23;
    p.culture_rate_change_q8 = 80;
    p.completed_this_turn = true;
    p.completed_civic = 0;
    p.government_change_considered = true;
    p.modified_boost = 6;
    p.free_boosts_on_new_era = 7;
    p.free_civic_boost_wonder_era = 9;
    p.repeated = 11;
    p.tourism_on_q8[63] = 4567;
    p.dominant_over[1] = true;
    p.turns_until_dominant[1] = 5;
    p.tourists_from[62] = 3;
    p.tourism_modifier = 16;
    p.alliance_tourism_q8 = 25;
    p.alliance_culture_q8 = 44;
    p.religious_tourism_reduction = 19;
    p.overall_tourism_reduction = 23;
    p.always_full_religious_tourism = 2;
    p.lifetime_culture_q8 = 10440;
    p.staycationers = 4;
    p.last_turn_staycationers = 6;
    p.last_turn_tourists_to = 7;
    p.extra_trade_route_modifier = 8;
    p.auto_themed_building = 1;
    p.locations = {Location(44, 765, 3)};
    p.culture_bomb_triggers = {Trigger(0, -1, -1, false)};
    p.tourism_into_favor = {TourismFavor(3, 2)};
    p.culture_bomb_converts_city = true;
    p.feature_unlocks = {Unlock(0, 1)};
    p.national_park_tourism_modifier_q8 = 91;
    p.great_work_tourism[0].modifier = -4;
    p.building_favor = {BuildingFavor(0, 5)};
    p.other_government_intolerance_multiplier_q8 = 122;
    p.other_government_intolerance_modifier = 6;
    p.auto_themed_building_slots = 8;
    p.auto_themed_wonder_slots = 9;
    p.all_great_works_tourism_modifier = 10;
    p.all_great_works_yield_modifier = 11;
    state.current = 1;
    state.pending = 0;
    state.adopted = 12;
    state.anarchy_end = 13;
    state.policy_change_turn = 88;
    state.government_grants[0] = true;
    state.usage[1] = 3;
    state.by_tier = {1, 0};
    state.grants[0] = state.purchased[1] = state.enacted[1] = state.active[1] = state.banned[0] = true;
    state.slots = {{1, 1}};
    state.previous = {{3, 0}};
    state.additions = {7, 2};
    state.removals = {3};
    state.replacements = {{0, 1, true}};
    state.modifiers = {{1, 2, -4}};
    state.policy_favor = {PolicyFavor(0, 41)};
    std::stringstream wire;
    WritePlayerCulture(wire, f.defs, p, state);
    GameCore::Game::Signals signals;
    std::vector<std::pair<Int, Int>> acquisitions;
    signals.civic_culturevated.Subscribe([&](Int owner, Int id) { acquisitions.emplace_back(owner, id); });
    loaded.game_signals = &signals;
    loaded.owner = 7;
    loaded.archive_id = 42;
    loaded.queue = {0};
    ReadPlayerCulture(wire, f.defs, loaded, after);
    p.game_signals = &signals;
    p.owner = 7;
    p.archive_id = 42;
    expect(loaded == p && acquisitions.empty() && wire.peek() == EOF, "culture fields round trip with live bindings");
    expect(after.current == 1 && after.pending == 0 && after.adopted == 12 && after.anarchy_end == 13 &&
           after.policy_change_turn == 88 && after.by_tier == state.by_tier && after.government_grants[0] &&
           after.usage[1] == 3 && after.slots == state.slots && after.previous == state.previous &&
           after.additions == state.additions && after.removals == state.removals && after.grants[0] &&
           after.purchased[1] && after.enacted[1] && after.active[1] && after.banned[0] &&
           after.modifiers[0].delta == -4 && after.replacements[0].all && after.policy_favor == state.policy_favor,
           "player culture owns policy stream");
    f.game.boosts = {{1, 100}};
    loaded.TriggerBoost(f.game, 1);
    expect(loaded.progress_q8[1] == 440, "inspiration already triggered");
    loaded.DoCulture(f.game, Simulation::Civics::CultureTurn{});
    expect(loaded.HasCivic(f.game, 1) && loaded.completed_civic == 1 && loaded.queue.empty() &&
           loaded.overflow_q8 == 31 && loaded.lifetime_culture_q8 == 10512 &&
           acquisitions == std::vector<std::pair<Int, Int>>{{7, 1}}, "loaded culture completes and prunes");

    std::stringstream legacy;
    // v1 has four policy arrays, two double-counted slot lists, three civic arrays and the queue.
    for (Int x : {1, 900, 17}) Write(legacy, x);
    for (int i = 0; i < 13; ++i) Write(legacy, 0);
    Write(legacy, 28);
    Write(legacy, -31);
    Write(legacy, true);
    for (Int x : {42, 1, 60, 91}) Write(legacy, x);
    ReadPlayerCulture(legacy, f.defs, loaded, after);
    expect(legacy.peek() == 91 && loaded.completed_this_turn && loaded.completed_civic == -1 &&
           loaded.overflow_q8 == 28 && loaded.culture_rate_change_q8 == -31 && loaded.auto_themed_building_slots == 0 &&
           after.current == 0 && after.pending == -1 && after.adopted == 17 && after.policy_change_turn == 42 &&
           !after.banned[0] && loaded.great_work_tourism[0].modifier == 0, "v1 migration resets later fields");

    std::istringstream truncated(wire.str().substr(0, 4));
    try {
        ReadPlayerCulture(truncated, f.defs, loaded, after);
        expect(false, "truncated culture should fail");
    } catch (const std::runtime_error&) {
        expect(!truncated && !loaded.completed_this_turn && loaded.archive_id == 42, "reset precedes failed read");
    }
}

void player_body() {
    namespace init = Initialization;
    using Part = init::PlayerPart;
    Test::ConstructionFixture f;
    f.gameplay.Initialize(713);
    f.map_rng.Initialize(56);
    f.techs.definitions = {{7}};
    f.techs.definitions[0].hash = 311;
    f.culture.definitions = {{12}};
    f.culture.definitions[0].hash = 411;
    f.policies.policies.resize(1);
    f.policies.policies[0].hash = 511;
    CultureCatalog catalog{f.culture, f.policies};
    f.game.InitializePlayerManager();
    auto& player = *f.game.AllocateInstance(1);
    player.game = &f.game;
    f.game.grants = &f.grants;
    auto& saved = f.grants.State(1);
    GameCore::Player::Techs techs(f.techs);
    GameCore::Player::Culture culture(f.culture);
    Policies::PlayerPolicies policies(f.policies);
    Policies::Context context{f.policies, f.culture, culture, f.techs, techs};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, techs, saved.treasury, f.culture, culture, influence, resources};
    upkeep.culture_turn.policies = &policies;
    upkeep.culture_turn.context = &context;
    player.upkeep = &upkeep;
    techs.queue = {0};
    techs.progress_q8 = {153};
    culture.progress_q8 = {489};
    culture.tourism_on_q8[7] = 322;
    policies.enacted[0] = true;
    init::PlayerStream stream{f.config};
    GameCore::Player::Instance::Formations groups(1);
    GameCore::Player::Bonuses bonuses{player};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.tech_rules = &f.techs;
    records.culture_catalog = &catalog;
    auto writer = [](Part part, auto& out, const auto&) {
        expect(part != Part::techs && part != Part::culture, "research writer delegated");
        Write(out, part);
        return true;
    };
    auto reader = [](Part part, auto& in, auto&) {
        Part actual{};
        Read(in, actual);
        return actual == part && part != Part::techs && part != Part::culture;
    };
    std::stringstream wire;
    stream.WritePlayer(wire, player, records, writer);
    player.upkeep = nullptr;
    expect(player.GetCulture() == &saved.culture && player.EditCulture() == &saved.culture &&
           player.GetTechs() == &saved.techs && player.EditTechs() == &saved.techs,
           "grant components visible before roster setup");
    stream.ReadPlayer(wire, player, records, reader);
    expect(wire.peek() == EOF && saved.techs.queue == IDs{0} && saved.techs.progress_q8 == IDs{153} &&
           saved.culture.progress_q8 == IDs{489} && saved.culture.tourism_on_q8[7] == 322 &&
           saved.policies.enacted.at(0), "restore research into grants before roster attachment");
    std::stringstream restored;
    stream.WritePlayer(restored, player, records, writer);
    expect(restored.str() == wire.str(), "research preserved across upkeep and grants");
    player.upkeep = &upkeep;
    techs.queue.clear();
    culture.tourism_on_q8[7] = 0;
    policies.enacted[0] = false;
    stream.ReadPlayer(restored, player, records, reader);
    expect(player.GetTechs()->queue == IDs{0} && player.GetCulture()->tourism_on_q8[7] == 322 &&
           policies.enacted.at(0), "restore into live turn state");
    std::stringstream rejected(wire.str());
    auto reject = [](auto operation) {
        try { operation(); }
        catch (const std::invalid_argument&) { return; }
        throw std::runtime_error("accepted inconsistent research bindings");
    };
    upkeep.culture_turn.context = nullptr;
    reject([&] { stream.ReadPlayer(rejected, player, records, reader); });
    GameCore::Game::Techs other;
    records.tech_rules = &other;
    records.culture_catalog = nullptr;
    reject([&] { stream.WritePlayer(rejected, player, records, writer); });
    expect(rejected.tellg() == 0 && rejected.tellp() == 0, "validate bindings before stream I/O");
    expect(!f.gameplay.calls && !f.map_rng.calls && f.gameplay.seed == 713 && f.map_rng.seed == 56,
           "player research serialization consumed RNG");
    player.upkeep = nullptr;
}

void previous_culture() {
    Fixture f;
    GameCore::Player::Culture p(f.game);
    Policies::PlayerPolicies state(f.rules);
    for (Int version : {25, 38, 39}) {
        std::stringstream wire;
        const auto integers = [&](std::initializer_list<Int> values) {
            for (auto x : values) Write(wire, x);
        };
        integers({version, 900, -1, -1, 12, 4});
        Write(wire, false);
        Write(wire, 0); // Government grants
        if (version == 25) {
            integers({1, 900});
            Write(wire, true); // Temporary government flags
        }
        integers({1, 901, 7});
        if (version >= 26) integers({1, 700, 901});
        integers({0, 0, 0, 0}); // Policy flags
        if (version >= 37) Write(wire, 0);
        integers({0, 0, 0, 0}); // Slots and additions
        if (version >= 38) integers({0, 0});
        integers({0, 0, 0, 0, 23, 31}); // Civic arrays, queue, overflow and rate
        Write(wire, true);
        integers({401, 28});
        if (version <= 30) integers({1, 16});
        Write(wire, 5);
        Write(wire, 64);
        for (int i = 0; i < 64; ++i) Write(wire, i);
        Write(wire, 64);
        for (int i = 0; i < 64; ++i) Write(wire, i == 63);
        integers({22, 23});
        if (version >= 28) Write(wire, 31);
        Write(wire, 9);
        if (version >= 35) Write(wire, 14);
        integers({0, 310, 1, 64});
        for (int i = 0; i < 64; ++i) Write(wire, 0);
        integers({41, -1, 0, 0});
        if (version >= 34) Write(wire, 0);
        Write(wire, false);
        if (version >= 30) Write(wire, 81);
        if (version >= 36) {
            integers({1, version, 0, 17});
            Write(wire, true);
        }
        if (version >= 37) Write(wire, 0);
        integers({256, 42, 0, 0, 11});
        if (version >= 32) Write(wire, 2);
        if (version >= 33) integers({18, 19});
        Write(wire, 0);
        if (version >= 38) Write(wire, 0);
        Write(wire, 55);
        ReadPlayerCulture(wire, f.defs, p, state);
        expect(wire.peek() == 55 && !state.government_grants[0] && state.usage[1] == 7 &&
               state.by_tier[1] == (version == 25 ? -1 : 1) && p.free_boosts_on_new_era == 5 &&
               p.tourism_on_q8[63] == 63 && p.dominant_over[63] && p.repeated == 11 &&
               p.great_work_tourism.size() == (version == 39 ? 1u : 2u) &&
               p.great_work_tourism.front().modifier == (version == 39 ? 17 : 0),
               "v25 discards government flags and v36 through v38 rebuild object modifiers");
    }
}

void archived() {
    GameCore::Game::Techs techs;
    GameCore::Game::Culture game;
    Policies::Rules rules;
    auto catalog = [](auto& rows, auto read) {
        std::uint32_t size;
        Read(std::cin, size);
        rows.resize(size);
        for (auto& row : rows) read(row);
    };
    auto node = [](auto& row) { Read(std::cin, row.hash); Read(std::cin, row.cost); };
    catalog(techs.definitions, node);
    catalog(game.definitions, node);
    auto key = [](auto& row) { Read(std::cin, row.hash); };
    catalog(rules.governments, key);
    catalog(rules.policies, key);
    std::vector<std::uint32_t> tiers;
    catalog(tiers, [](auto& hash) { Read(std::cin, hash); });
    rules.governments_by_tier.resize(tiers.size());
    CultureCatalog defs{game, rules, tiers};
    ReadTechs(std::cin, techs);
    ReadCulture(std::cin, game);
    WriteCulture(std::cout, game);

    GameCore::Player::Techs science(techs);
    Policies::PlayerPolicies policies(rules);
    GameCore::Player::Culture culture(game);
    for (int i = 0; i < 4; ++i) {
        ReadPlayerTechs(std::cin, techs, science);
        ReadPlayerCulture(std::cin, defs, culture, policies);
        WritePlayerTechs(std::cout, techs, science);
        WritePlayerCulture(std::cout, defs, culture, policies);
        if (i % 2 == 0) {
            science.DoResearch(techs, Research::ScienceInputs{});
            culture.ChangeCurrentCulturalProgress(game, 2560);
            WritePlayerTechs(std::cout, techs, science);
            WritePlayerCulture(std::cout, defs, culture, policies);
        }
    }
    expect(std::cin.peek() == EOF, "unread archived bytes");
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archived();
        return 0;
    }
    technology();
    graph();
    culture_fields();
    player_culture();
    player_body();
    previous_culture();
}
