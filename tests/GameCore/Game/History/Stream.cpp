#include "GameComponentFixture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/Game/History/Stream.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "ConstructionFixture.hpp"

#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

namespace {
using namespace Simulation;
using namespace Simulation::History;
using Extra = std::vector<std::pair<Hash, Id>>;
namespace init = Initialization;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    GameCore::Game::Capabilities::Manager caps;
    VariantKeys keys;
    TrainingDistricts districts{map, {}};
    TeleportOperations::World lookup{world, districts};
    GameCore::Game::DiplomaticRelations relations{3};
    GameCore::Player::Diplomacy players[3];
    Requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    GameCore::Game::History::Manager manager{ages, lookup, queries};
    Archive wire{manager};
    Fixture() {
        config.eras = {{0x91234567, 1}, {0x10203040, 0}};
        game.allocation = {0, 1, 2};
        for (Id id : game.allocation) {
            game.players[id].id = id;
            config.slots[id].level = init::major;
            processor.players[id].valid = processor.players[id].alive = true;
            players[id].player = id;
            relations.players[id] = &players[id];
        }
        game.InitializeLists();
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(Capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        gameplay.Initialize(42);
        map_rng.Initialize(999);
    }
    void no_draw() const {
        check(gameplay.seed == 42 && !gameplay.calls && map_rng.seed == 999 && !map_rng.calls,
              "history changed RNG");
    }
};

// Construct expected bytes independently of the production wire helpers.
std::string words(std::initializer_list<Hash> values) {
    std::string bytes;
    for (auto value : values)
        for (int i = 0; i < 4; ++i) bytes += char(value >> (8*i));
    return bytes;
}

void lifecycle() {
    Fixture f;
    GameCore::XP2::Context::Instance context;
    GameCore::XP2::Game::Instance registry{context, [&](Components::Group, std::string_view) {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    registry.resolve_game = Simulation::Test::GameFactory;
    registry.RegisterComponents();
    check(registry.history_index == 22 && registry.history_hash == GameCore::Utilities::MakeHash("HistoryManager") &&
          !GameCore::Game::History::Manager::Get(registry) && !GameCore::Game::History::Manager::Edit(registry), "XP2 history registration");
    GameCore::Game::History::Manager::RegisterComponent(registry, "HistoryManager", [&] {
        return GameCore::Game::History::Manager::CreateComponent(f.ages, f.lookup, f.queries, f.keys).release();
    });
    check(registry.history_index == 22, "factory replacement moved component");
    registry.resolve_map = Simulation::Test::MapFactory;
    registry.CreateComponents();
    auto* manager = GameCore::Game::History::Manager::Edit(registry);
    check(manager && GameCore::Game::History::Manager::Get(registry) == manager && manager->GetParent() == &f.game &&
          manager->EditParent() == &f.game && manager->archive_id == 0xfffffu &&
          manager->GetMomentList().empty() && !f.ages.live_history, "constructed manager");
    std::ostringstream empty;
    empty << *manager;
    check(empty.str() == words({2, 0, 0}), "initial counter and list");
    f.game.components = &registry;
    f.game.InitializeBaseComponents();
    check(manager->parent == &registry && f.ages.live_history == manager && f.keys.size() == 2,
          "component initialization attaches the native game parent");
    manager->definitions[0xca271f14].era_score = 1;
    f.relations.SetHasMet(0, 1, 1);
    f.relations.SetHasMet(0, 2, 1);
    auto& signals = f.game.GetSignals();
    signals.players_met.Emit(0, 1);
    check(manager->GetMomentByID(0) && f.scores.GetPlayerCurrentScore(0) == 1,
          "registered history receives contact");
    registry.live.clear();
    check(!GameCore::Game::History::Manager::Get(registry) && !GameCore::Game::History::Manager::Edit(registry) && !f.ages.live_history,
          "destroyed component detached");
    signals.players_met.Emit(0, 1);
    check(f.scores.GetPlayerCurrentScore(0) == 1, "destroyed listener detached");
    f.no_draw();
}

void values() {
    GameCore::Game::History::Moment original(15, 2, {4, 6}, {{8, 5}, {8, 1}});
    original.id = 11;
    original.turn = 10;
    original.era = 3;
    original.era_score = 4;
    original.commemorated = true;
    original.city_name = "Left";
    original.other_city_name = "Right";
    original.unit_citizen_name = "Name";
    auto verify = [&](const GameCore::Game::History::Moment& m) {
        check(m.type == 15 && m.actor == 2 && m.location == PlotCoord{4, 6} &&
              m.id == 11 && m.turn == 10 && m.era == 3 && m.era_score == 4 && m.commemorated &&
              m.extra == Extra{{8, 5}, {8, 1}} && m.city_name == "Left" &&
              m.other_city_name == "Right" && m.unit_citizen_name == "Name",
              "moment value semantics");
    };
    GameCore::Game::History::Moment copy(original);
    GameCore::Game::History::Moment assigned;
    check(&(assigned = original) == &assigned, "copy assignment result");
    original.extra.clear();
    original.city_name.clear();
    verify(copy);
    verify(assigned);
    {
        GameCore::Game::History::Moment moved(std::move(copy));
        verify(moved);
        check(&(original = std::move(assigned)) == &original, "move assignment result");
    }
    verify(original);
}

void era_keys() {
    Fixture f;
    auto& wire = f.wire;
    check(wire.IndexToHash(0) == 0x91234567 && wire.IndexToHash(1) == 0x10203040 &&
          wire.IndexToHash(Id(0x91234567)) == 0x91234567 && wire.IndexToHash(8) == UINT32_MAX &&
          wire.HashToIndex(0x10203040) == 1 && wire.HashToIndex(0) == 0 &&
          wire.HashToIndex(8) == -1 && wire.HashToIndex(UINT32_MAX) == -1,
          "era hash and index fallbacks");
    std::stringstream bytes;
    wire.WriteIndexToHash(bytes, 1);
    check(&wire.WriteEra(bytes, 0) == &bytes && bytes.str() == words({0x10203040, 0x91234567}),
          "era writer");
    Id era;
    check(&wire.ReadEra(bytes, era) == &bytes && era == 1, "era reader");
    std::swap(f.config.eras[0], f.config.eras[1]);
    wire.ReadEra(bytes, era);
    check(era == 1, "era lookup uses current definitions");
    f.no_draw();
}

void moment() {
    Fixture f;
    auto& wire = f.wire;
    const Extra pairs{{0xff004455, -1}, {0xff004455, 42}, {UINT32_MAX, -2}};
    std::stringstream extra;
    wire.WriteExtra(extra, pairs);
    const auto encoded = words({3, 0xff004455, UINT32_MAX, 0xff004455, 42, UINT32_MAX, 0xfffffffe});
    check(extra.str() == encoded, "extra field order");
    Extra result{{55, 23}};
    wire.ReadExtra(extra, result);
    check(result == pairs, "retain duplicate and invalid keys verbatim");

    GameCore::Game::History::Moment m(0xf1234567, 2, {-2, 7}, pairs);
    m.id = 444;
    m.turn = 59;
    m.era = 0;
    m.commemorated = true;
    m.era_score = -4;
    m.SetCityName("A");
    std::string other = "XYZ", citizen = "xx";
    m.SetOtherCityName(other);
    m.SetUnitCitizenName(citizen);
    other.clear();
    citizen.clear();
    check(m.other_city_name == "XYZ" && m.unit_citizen_name == "xx", "name values copied");
    const auto expected = words({8, m.type, 59, 0xfffffffe, 7, 2, 444}) + '\1' +
        words({0x91234567}) + encoded + words({1}) + "A" + words({2}) + "xx" +
        words({3}) + "XYZ" + words({0xfffffffc});
    std::stringstream bytes;
    check(&wire.WriteMoment(bytes, m) == &bytes && bytes.str() == expected, "moment wire order");
    GameCore::Game::History::Moment restored;
    check(&wire.ReadMoment(bytes, restored) == &bytes && restored.type == m.type &&
          restored.turn == 59 && restored.location == m.location && restored.actor == 2 &&
          restored.id == 444 && restored.commemorated && restored.era == 0 &&
          restored.extra == pairs && restored.city_name == "A" && restored.other_city_name == "XYZ" &&
          restored.unit_citizen_name == "xx" && restored.era_score == -4, "moment reader");
    std::stringstream rows;
    wire.WriteMoments(rows, {m, m});
    check(rows.str() == words({2}) + expected + expected, "moment vector");
    std::vector<GameCore::Game::History::Moment> output(4);
    wire.ReadMoments(rows, output);
    check(output.size() == 2 && output[1].id == 444 && output[0].extra == pairs,
          "replace moment list");
    f.no_draw();
}

void legacy() {
    Fixture f;
    f.manager.definitions[22].era_score = 10;
    f.manager.definitions[23] = {};
    f.scores.ChangeExtraScorePerPrideMoment(0, 5);
    for (Hash v = 1; v <= 9; ++v) {
        std::string bytes = words({v, 22, 45, 3, 7, 0});
        if (v < 4) bytes += words({0x10203040, 2, 0x91234567});
        if (v >= 2) bytes += words({9});
        if (v >= 5) bytes += '\1';
        if (v >= 3) bytes += words({0x10203040});
        if (v >= 4) bytes += words({1, 7, 77});
        if (v >= 6) bytes += words({1}) + "A" + words({1}) + "B";
        if (v >= 7) bytes += words({1}) + "C";
        if (v >= 8) bytes += words({6});
        std::istringstream in(bytes + '!');
        GameCore::Game::History::Moment m;
        m.commemorated = true;
        m.id = m.era = m.era_score = 111;
        m.city_name = m.other_city_name = m.unit_citizen_name = "old";
        m.extra = {{77, 88}};
        f.wire.ReadMoment(in, m);
        const Extra old{{77, 88}, {player_era, 1}, {other_player, 2}, {0x569de29b, 0}};
        check(in.get() == '!' && m.id == (v >= 2 ? 9 : -1) && m.era == (v >= 3 ? 1 : -1) &&
              m.commemorated == (v >= 5) && m.extra == (v >= 4 ? Extra{{7, 77}} : old) &&
              m.city_name == (v >= 6 ? "A" : "old") && m.unit_citizen_name == (v >= 6 ? "B" : "old") &&
              m.other_city_name == (v >= 7 ? "C" : "old") && m.era_score == (v >= 8 ? 6 : 10),
              "moment version gates and legacy base score");
    }
    for (Hash type : {23, 24}) {
        GameCore::Game::History::Moment m;
        m.extra = {{player_era, 5}};
        m.era_score = 8;
        std::istringstream in(words({1, type, 1, 0, 0, 0, 1, UINT32_MAX, 123456}));
        f.wire.ReadMoment(in, m);
        check(!m.era_score && m.extra == Extra{{player_era, 5}},
              "missing optional score or definition, legacy sentinel and collision");
    }
    f.no_draw();
}

void restore() {
    Fixture f;
    auto& manager = f.manager;
    manager.Initialize(f.keys);
    auto& signals = f.game.GetSignals();
    Id events = 0;
    auto remove = signals.moment_recorded.Subscribe([&](Id, Hash, Id) { ++events; });
    manager.definitions[22].era_score = 2;
    manager.definitions[22].repeat_turn_cooldown = 2;
    f.processor.turn = 14;
    const auto row = words({1, 22, 12, 3, 4, 0, UINT32_MAX, 2, UINT32_MAX});
    std::stringstream bytes(words({2, 1}) + row + words({501}) + '!');
    check(&(bytes >> manager) == &bytes && bytes.get() == '!' && manager.GetMomentByID(-1) &&
          manager.GetMomentByID(-1)->GetExtraData(other_player) == 2 &&
          !events && !f.scores.GetPlayerCurrentScore(0), "load without replay");
    GameCore::Game::History::Moment next(22, 0, {1, 1});
    manager.HandleMoment(next);
    check(next.id == -1 && manager.GetMomentList().size() == 1 && !events,
          "cooldown reads restored turn");
    ++f.processor.turn;
    manager.HandleMoment(next);
    check(next.id == 501 && manager.GetMomentByID(501) && events == 1 &&
          f.scores.GetPlayerCurrentScore(0) == 2, "resume explicit counter and signals");
    std::ostringstream saved;
    check(&(saved << manager) == &saved && saved.str().starts_with(words({2, 2, 8, 22})) &&
          saved.str().ends_with(words({502})), "manager writer");
    std::istringstream old(words({1, 1}) + row + '!');
    old >> manager;
    manager.HandleMoment(next);
    check(old.get() == '!' && next.id == 0 && !manager.GetMomentByID(501) && events == 2,
          "legacy manager defaults next ID to zero independent of count");
    std::istringstream short_body(words({2, 2}) + row + words({8, 123, 456}));
    bool failed = false;
    try { short_body >> manager; }
    catch (const std::runtime_error&) { failed = true; }
    check(failed && manager.GetMomentList().size() == 2 && manager.GetMomentList()[1].type == 123 &&
          manager.GetMomentList()[1].turn == 456 && events == 2, "truncation preserves consumed prefix");
    std::ostringstream blocked;
    blocked.setstate(std::ios::badbit);
    failed = false;
    try { blocked << manager; }
    catch (const std::runtime_error&) { failed = true; }
    check(failed && events == 2, "failed save produces no callback");
    remove();
    f.no_draw();
}

void ranking() {
    Fixture f;
    auto& manager = f.manager;
    for (auto [type, actor] : Extra{{41, 1}, {42, 0}, {43, 1}, {44, 2}, {45, 0}, {46, 0}, {47, 2}}) {
        manager.definitions[type].era_score = 1;
        GameCore::Game::History::Moment m(type, actor, PlotCoord::Default());
        manager.HandleMoment(m);
    }
    manager.EditMomentByID(6)->era = 1;
    manager.definitions[42].era_score = 3;
    manager.definitions[44].era_score = 4;
    manager.definitions[45].era_score = -2;
    manager.definitions.erase(46);
    f.scores.ChangeExtraScorePerPrideMoment(1, 2);
    f.relations.SetHasMet(0, 1, 9);
    const auto& rows = manager.GetMomentList();
    const RivalMoments rival{0, f.game.GetPlayer(0), f.queries};
    check(PlayerMoments{0, 1}(rows[0]) && !PlayerMoments{0, 1}(rows[1]) &&
          rival(rows[0]) && !rival(rows[1]) && !rival(rows[3]) && !rival(rows[6]) &&
          GlobalMoments{1}(rows[6]) && !GlobalMoments{1}(rows[3]), "era and contact predicates");
    std::vector<GameCore::Game::History::Moment> out(4);
    Id visits = 0;
    manager.FindTopMoments(-1, out, [&](const GameCore::Game::History::Moment&) { ++visits; return true; });
    check(out.empty() && visits == 7, "nonpositive limit still visits all records");
    manager.FindTopMoments(8, out, [](const GameCore::Game::History::Moment& m) { return m.type != 44; });
    check(out.size() == 4 && out[0].id == 0 && out[1].id == 1 && out[2].id == 2 &&
          out[3].id == 6, "stable score ties, filtered, missing and negative definitions");
    manager.FindGlobalTopMoments(0, 2, out);
    check(out.size() == 2 && out[0].id == 3 && out[1].id == 0 && out[0].era_score == 1,
          "live weights with recorded scores");
    out[0].id = 99;
    check(rows[3].id == 3, "detached results");
    manager.FindPlayerTopMoments(0, 0, 20, out);
    check(out.size() == 1 && out[0].id == 1, "own moments");
    manager.FindRivalTopMoments(0, 0, 20, out);
    check(out.size() == 2 && out[0].id == 0 && out[1].id == 2, "known rivals");
    f.relations.SetHasMet(0, 2, 10);
    manager.FindRivalTopMoments(0, 0, 1, out);
    check(out.size() == 1 && out[0].id == 3, "renewed contact query");
    manager.FindRivalTopMoments(0, -1, 1, out);
    check(out.empty(), "reject missing observer");
    f.no_draw();
}

void archived(const char* path, std::streamoff offset, std::size_t length, Id count) {
    std::ifstream in(path, std::ios::binary);
    in.seekg(offset);
    check(bool(in), "missing local history archive");
    Fixture f;
    f.config.eras.clear();
    for (auto name : {"ERA_ANCIENT", "ERA_CLASSICAL", "ERA_MEDIEVAL", "ERA_RENAISSANCE",
                      "ERA_INDUSTRIAL", "ERA_MODERN", "ERA_ATOMIC", "ERA_INFORMATION", "ERA_FUTURE"})
        f.config.eras.push_back({GameCore::Utilities::MakeHash(name), Id(f.config.eras.size() + 1)});
    in >> f.manager;
    const auto& rows = f.manager.GetMomentList();
    check(in.tellg() == offset + std::streamoff(length) && rows.size() == Hash(count),
          "archive length and records");
    for (Id id = 0; id < count; ++id)
        check(rows[id].id == id && rows[id].era >= 0 && rows[id].era < 9,
              "record index and era hash");
    if (count == 1) {
        const auto& m = rows.front();
        check(m.type == 0x870dcb50 && !m.actor && m.turn == 1 && m.era_score == 2 &&
              m.extra == Extra{{0xfff6ad73, 15}}, "archived first pantheon");
    } else {
        std::set<Hash> types;
        std::set<Id> eras_seen;
        Id score = 0, cities = 0, citizens = 0, other_cities = 0;
        for (const auto& m : rows) {
            score += m.era_score;
            types.insert(m.type);
            eras_seen.insert(m.era);
            cities += !m.city_name.empty();
            citizens += !m.unit_citizen_name.empty();
            other_cities += !m.other_city_name.empty();
        }
        check(types.size() == 133 && eras_seen.size() == 9 && score == 2830 &&
              cities == 4121 && citizens == 50 && other_cities == 48 &&
              rows.front().actor == 11 && rows.front().era == 0 && rows.back().turn == 592 &&
              rows.back().era == 8, "archived history totals and endpoints");
    }
    std::ostringstream out;
    out << f.manager;
    std::string original(length, 0);
    in.seekg(offset);
    in.read(original.data(), length);
    check(out.str() == original && out.str().ends_with(words({Hash(count)})), "archived history bytes");
    f.no_draw();
    std::cout << "Matched " << count << " moments in " << length << " bytes.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 4) {
        archived(argv[1], 71575366, 863801, 10439);
        archived(argv[2], 67504314, 863801, 10439);
        archived(argv[3], 979859, 73, 1);
        return 0;
    }
    lifecycle();
    values();
    era_keys();
    moment();
    legacy();
    restore();
    ranking();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
