#include "GameCore/Congress/Manager.hpp"
#include "Serialization/PlayerHeroesStream.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Id;
using init::Hash;
using Counts = std::vector<Id>;
using Weights = std::vector<Heroes::Weight>;
using Claims = std::vector<GameCore::Player::HeroClaimData>;
constexpr Hash classes[]{0xf1234001, 0xf1234002, 0xf1234003};
constexpr Hash ancient = 0x8abba123, modern = 0x7ce10345;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void reject(auto operation) {
    try { operation(); }
    catch (const std::invalid_argument&) { return; }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("expected stream rejection");
}

std::string words(std::initializer_list<Hash> data) {
    std::string result;
    for (Hash value : data)
        for (int i = 0; i < 4; ++i) result += char(value >> (8 * i));
    return result;
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    TrainingDistricts districts{map, {}};
    TeleportOperations::World lookup{world, districts};
    GameCore::Game::DiplomaticRelations relations{2};
    Requirements::RelationQueries queries{relations, processor.turn, {}, [](Id) { return true; }};
    GameCore::Game::History::Manager history{ages, lookup, queries};
    Identity::Context context;
    GameCore::Game::HeroesManager manager{context};
    PlayerEffects::Grants projects{game.players[0]};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{grants.State(0).treasury, congress};
    GameCore::Player::Heroes& owner = manager.players.try_emplace(0, manager, 0, projects, stats).first->second;
    init::PlayerHeroesStream stream{owner, {history}, classes};

    Fixture() {
        config.eras = {{ancient, 0}, {modern, 1}};
        game.InitializePlayerManager();
        game.grants = &grants;
        grants.hero_manager = &manager;
        auto* player = game.AllocateInstance(0);
        check(player && &player->GetHeroes() == &owner, "fresh player slot binds its registered heroes");
        manager.enabled = true;
        for (Id i = 0; i < 3; ++i) manager.classes[i] = {};
        owner.Reset();
        gameplay.Initialize(42);
        map_rng.Initialize(999);
    }

    void no_draw() const {
        check(gameplay.seed == 42 && !gameplay.calls && !gameplay.resets &&
              map_rng.seed == 999 && !map_rng.calls && !map_rng.resets,
              "stream consumed RNG");
    }
};

void class_types() {
    Fixture f;
    auto& s = f.stream;
    check(s.HashToIndex(1) == 1 && s.HashToIndex(classes[2]) == 2 && s.HashToIndex(3) == -1 &&
          s.IndexToHash(1) == classes[1] && s.IndexToHash(Id(classes[0])) == classes[0] &&
          s.IndexToHash(3) == UINT32_MAX && s.IndexToHash(-1) == UINT32_MAX, "hero class lookup");
    std::stringstream wire;
    s.WriteIndexToHash(wire, Id(classes[1]));
    s.WriteClass(wire, 0);
    s.WriteClass(wire, -42);
    check(wire.str() == words({classes[1], classes[0], UINT32_MAX}), "class hash and sentinel");
    for (Id expected : {1, 0, -1}) {
        Id value;
        s.ReadClass(wire, value);
        check(value == expected, "class decode");
    }
    Id value = 9;
    reject([&] { s.ReadClass(wire, value); });
    check(value == 9, "short class overwrite");
    reject([&] { s.WriteIndexToHash(wire, 0); });
    reject([&] { s.WriteClass(wire, 1); });
    f.no_draw();
}

void flags() {
    Fixture f;
    auto& s = f.stream;
    auto& flags = f.owner.discovered;
    flags = {true, false, true};
    std::ostringstream out;
    check(s.WriteIndexHashArray(out, flags) &&
          out.str() == words({3, classes[0]}) + '\1' + words({classes[1]}) + '\0' + words({classes[2]}) + '\1',
          "one bool byte per class in definition order");
    std::istringstream changed(words({4, classes[1]}) + '\1' + words({0xdeadbeef}) + '\1' +
                               words({0}) + '\0' + words({classes[1]}) + '\0' + 'x');
    check(s.ReadIndexHashArray(changed, flags) && changed.get() == 'x' &&
          flags == std::vector<bool>{false, false, true}, "unknown, ordinal, duplicate and absent keys");
    std::istringstream short_flags(words({2, classes[0]}) + '\1' + words({classes[2]}));
    reject([&] { s.ReadIndexHashArray(short_flags, flags); });
    check(flags[0] && flags[2], "prior writes survive truncation");
    flags.pop_back();
    std::stringstream wrong;
    reject([&] { s.ReadIndexHashArray(wrong, flags); });
    reject([&] { s.WriteIndexHashArray(wrong, flags); });
    check(wrong.good() && wrong.str().empty(), "mismatched flag storage");
    f.no_draw();
}

void entries() {
    Fixture f;
    auto& s = f.stream;
    GameCore::Player::HeroClaimData claim;
    check(claim == GameCore::Player::HeroClaimData{-1, -1, -1, -1}, "new claims start unset");
    Heroes::Weight weight{};
    std::stringstream wire;
    s.WriteWeight(wire, {2, -11});
    s.WriteClaim(wire, {1, 1, -100, 0});
    check(wire.str() == words({6, classes[2], Hash(-11), 6, classes[1], modern, Hash(-100), ancient}),
          "nested records use class and era hashes");
    s.ReadWeight(wire, weight);
    s.ReadClaim(wire, claim);
    check(weight == Heroes::Weight{2, -11} && claim == GameCore::Player::HeroClaimData{1, 1, -100, 0}, "nested values");
    std::istringstream old(words({5, 9, ancient, 20, 3, 0, 88}));
    claim.last_era = 12;
    s.ReadClaim(old, claim);
    s.ReadWeight(old, weight);
    check(claim == GameCore::Player::HeroClaimData{-1, 0, 20, 12} && weight == Heroes::Weight{0, 88} && old.peek() == EOF,
          "nested version 5 preserves prior last era and next record");
    std::istringstream truncated(words({6, classes[0], 789, 52}));
    reject([&] { s.ReadClaim(truncated, claim); });
    check(claim == GameCore::Player::HeroClaimData{0, -1, 52, 12}, "short claim ordered writes");
    reject([&] { s.ReadWeight(truncated, weight); });
    wire.setstate(std::ios::badbit);
    reject([&] { s.WriteWeight(wire, weight); });
    reject([&] { s.WriteClaim(wire, claim); });
    f.no_draw();
}

void sequences() {
    Fixture f;
    auto& s = f.stream;
    Weights weights{{2, -1}, {0, 0}};
    Claims claims{{1, 0, 12, 1}, {1, 1, 23, -1}};
    std::stringstream wire;
    s.WriteWeights(wire, weights);
    s.WriteClaims(wire, claims);
    check(wire.str() == words({2, 6, classes[2], UINT32_MAX, 6, classes[0], 0,
                               2, 6, classes[1], ancient, 12, modern, 6, classes[1], modern, 23, UINT32_MAX}),
          "counted vectors preserve duplicate claims and weight order");
    s.ReadWeights(wire, f.owner.order);
    s.ReadClaims(wire, f.owner.claims);
    check(f.owner.order == weights && f.owner.claims == claims && wire.peek() == EOF, "sequence values");
    std::istringstream old(words({0, 1, 5, classes[1], modern, 19}));
    s.ReadWeights(old, weights);
    s.ReadClaims(old, claims);
    check(weights.empty() && claims == Claims{{1, 1, 19, -1}}, "old claim is a new row");
    std::istringstream truncated(words({1, 6, classes[0], ancient}));
    reject([&] { s.ReadClaims(truncated, claims); });
    check(claims == Claims{{0, 0, -1, -1}}, "truncated claim appended before decoding");
    reject([&] { s.ReadWeights(truncated, f.owner.order); });
    check(f.owner.order.empty(), "clear before count read");
    wire.setstate(std::ios::badbit);
    reject([&] { s.WriteWeights(wire, weights); });
    reject([&] { s.WriteClaims(wire, claims); });
    f.no_draw();
}

std::string record(Hash version) {
    auto bytes = words({version, 3, classes[0]}) + '\0' + words({classes[1]}) + '\1' +
                 words({classes[2]}) + '\0' + words({71});
    if (version >= 2) bytes += words({2, 9, Hash(-3)});
    if (version >= 4) bytes += words({1, 19});
    if (version >= 3) bytes += words({1, 6, classes[2], 44});
    if (version >= 5) bytes += words({1, 6, classes[0], modern, 31, ancient});
    return bytes;
}

void versions() {
    Fixture f;
    auto& p = f.owner;
    p.discovery_project = 8;
    for (Hash v = 1; v <= 6; ++v) {
        p.discovered = {true, false, true};
        p.hut_chance = 4;
        p.influence_chance = {1};
        p.suzerain_count = {2};
        p.order = {{0, 3}};
        p.claims = {{1, 2, 3, 4}};
        std::istringstream in(record(v) + 'x');
        f.stream.ReadHeroes(in);
        check(in.get() == 'x' && p.discovered == std::vector<bool>{false, true, false} &&
              p.hut_chance == 71 && p.discovery_project == 8, "base fields and record boundary");
        check(p.influence_chance == (v >= 2 ? Counts{9, -3} : Counts{1}) &&
              p.suzerain_count == (v >= 4 ? Counts{19} : Counts{2}) &&
              p.order == (v >= 3 ? Weights{{2, 44}} : Weights{{0, 3}}) &&
              p.claims == (v >= 5 ? Claims{{0, 1, 31, 0}} : Claims{{1, 2, 3, 4}}),
              "gates preserve omitted vectors and honor separate nested versions");
    }
    std::ostringstream out;
    f.stream.WriteHeroes(out);
    check(out.str() == record(6), "version 6 wire order and lengths");
    p.Reset();
    check(p.influence_chance == Counts(64) && p.suzerain_count == Counts(64), "reset sizes after load");
    auto truncated = out.str();
    truncated.pop_back();
    std::istringstream short_wire(truncated);
    reject([&] { f.stream.ReadHeroes(short_wire); });
    check(p.claims == Claims{{0, 1, 31, -1}} && p.hut_chance == 71, "prior state writes before truncation");
    p.discovered.clear();
    reject([&] { f.stream.WriteHeroes(out); });
    f.no_draw();
}

void player_body() {
    Fixture f;
    auto& p = f.game.players[0];
    init::PlayerStream stream{f.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{p};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.heroes_stream = &f.stream;
    using Part = init::PlayerPart;
    const auto write = [](Part part, std::ostream& out, const auto&) {
        MessageStream::Write(out, part);
        return part != Part::heroes;
    };
    const auto read = [](Part part, std::istream& in, auto&) {
        Part actual;
        MessageStream::Read(in, actual);
        return part == actual && part != Part::heroes;
    };
    auto& owner = f.owner;
    owner.order = {{2, 90}};
    owner.claims = {{1, 0, 23, 1}};
    owner.discovered[1] = true;
    owner.influence_chance[63] = 7;
    owner.suzerain_count[3] = 5;
    std::stringstream wire;
    stream.WritePlayer(wire, p, records, write);
    owner.Reset();
    stream.ReadPlayer(wire, p, records, read);
    check(wire.peek() == EOF && owner.GetNextHeroClassDiscovery() == 2 && owner.IsHeroDiscovered(1) &&
          owner.GetHeroLastAppearanceEra(1) == 1 && owner.influence_chance[63] == 7 &&
          owner.suzerain_count[3] == 5, "player dispatch restores live gameplay state");
    std::stringstream bad;
    owner.id = 1;
    reject([&] { stream.WritePlayer(bad, p, records, write); });
    owner.id = 0;
    GameCore::Game::HeroesManager other{f.context};
    f.grants.hero_manager = &other;
    reject([&] { stream.ReadPlayer(bad, p, records, read); });
    check(bad.good() && bad.str().empty(), "wrong player or manager rejected before I/O");
    f.no_draw();
}

void archived() {
    Fixture f;
    f.manager.classes.clear();
    f.stream.classes = {};
    while (std::cin.peek() != EOF) {
        f.owner.Reset();
        f.owner.influence_chance.clear();
        f.owner.suzerain_count.clear();
        f.stream.ReadHeroes(std::cin);
        check(f.owner.discovered.empty() && !f.owner.hut_chance &&
              f.owner.influence_chance == Counts(64) && f.owner.suzerain_count == Counts(64) &&
              f.owner.order.empty() && f.owner.claims.empty(), "archived inactive state");
        f.stream.WriteHeroes(std::cout);
    }
    f.no_draw();
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archived();
        return 0;
    }
    class_types();
    flags();
    entries();
    sequences();
    versions();
    player_body();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
