#include "c6/requirements/game_effects_requirements_player_is_suzerain_of_x.hpp"
#include "requirement_fixture.hpp"
#include "c6/envoy_requirements.hpp"

#include "c6/diplomatic_collections.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/found_city.hpp"
#include "c6/relations.hpp"
#include "c6/stats.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using Int = std::int32_t;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    diplomacy::DiplomaticRelations game{5};
    diplomacy::PlayerDiplomacy diplomacy[5];
    initialization::Player players[5];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]}, x{players[3]}, y{players[4]};
    const PlayerView* views[5]{&a, &b, &c, &x, &y};
    influence::PlayerInfluence influence[5];
    dismissal_commands::Player levy[5];
    influence::EnvoyOrders orders{game};
    initialization::Configuration configuration;
    Int turn = 7;
    Int majors[3]{0, 1, 2};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(3),
                      std::make_shared<ModifierObject>(0)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->instance_id;
            return std::nullopt;
        },
        [this](Int id) { return id >= 0 && id < 5 ? views[id] : nullptr; },
        nullptr, nullptr, &configuration};
    RelationQueries r{game, turn, majors, [](Int) { return true; }};
    EnvoyQueries envoys{r, orders};

    Fixture() {
        for (Int id = 0; id < 5; ++id) {
            players[id].id = diplomacy[id].player = id;
            game.players[id] = &diplomacy[id];
            auto kind = id < 3 ? influence::Kind::major : influence::Kind::minor;
            levy[id].level = influence::CivilizationLevel{id < 3, id >= 3};
            orders.players.emplace(id, influence::EnvoyPlayer{influence[id], levy[id], kind});
            orders.alive.push_back(id);
        }
    }
};

void shared() {
    Fixture f;
    auto& game = f.game;
    check(game.SharesSuzerain(1, 1) && game.GetSharesSuzerainTurn(1, 1) == -1 &&
          !game.SharesSuzerain(1, 0) && game.GetSharesSuzerainTurn(0, 1) == -1, "unset pairs");
    game.SetSharesSuzerain(1, 0, true, 10);
    check(game.SharesSuzerain(0, 1) && game.GetSharesSuzerainTurn(1, 0) == 10 &&
          !game.SharesSuzerain(1, 2), "symmetric value and turn");
    game.SetSharesSuzerain(0, 1, true, 12);
    check(game.GetSharesSuzerainTurn(1, 0) == 12, "refresh date even on same value");
    game.SetSharesSuzerain(0, 1, false, 15);
    check(!game.SharesSuzerain(1, 0) && game.GetSharesSuzerainTurn(0, 1) == 15, "stop sharing");
}

void tokens() {
    Fixture f;
    PlayerHasGivenInfluenceTokens two(f.q, f.envoys, 767), zero(f.q, f.envoys);
    check(two.Initialize(f.params) && !two.IsMet() && zero.Initialize(f.params) && zero.IsMet(),
          "zero minimum and positive threshold");
    auto& x = f.orders.players.at(3);
    x.received[0] = 1;
    x.virtual_tokens[0] = 1;
    f.envoys.token.Emit(f.a, f.y, 1, 0, true);
    check(!two.IsMet() && two.Test() == Met, "different recipient");
    f.envoys.token.Emit(f.b, f.x, -3, 1, false);
    check(two.IsMet(), "other sender triggers recount including virtual tokens");
    x.virtual_tokens[0] = 0;
    two.OnPlayerGaveInfluenceToken(f.a, f.x);
    check(!two.IsMet(), "token loss");
    f.params.context.reset();
    check(zero.Initialize(f.params) && !zero.IsMet(), "missing context");
}

void suzerain() {
    Fixture f;
    PlayerIsSuzerain current(f.q, f.envoys);
    check(current.Initialize(f.params) && current.Test() == NotMet, "no suzerain");
    f.levy[3].suzerain = 0;
    f.envoys.token.Emit(f.a, f.y, 1, -1, false);
    check(!current.IsMet(), "other city");
    f.envoys.token.Emit(f.b, f.x, 1, -1, false);
    check(current.IsMet(), "direct suzerain");
    f.levy[3].suzerain = 1;
    current.OnPlayerGaveInfluenceToken(f.a, f.x);
    check(!current.IsMet(), "changed suzerain");
    namespace col = modifiers::collections;
    col::Roster roster;
    congress::EmergencyStore events;
    col::DiplomaticRoster groups{roster, events, f.game};
    auto source = std::make_shared<modifiers::ModifierObject>(42);
    int calls = 0;
    groups.alliance = [&](const modifiers::Object& object) -> std::optional<col::AllianceReference> {
        ++calls;
        if (object == source) return col::AllianceReference{1, 0, 2};
        return {};
    };
    influence::AlliancePlayersShareSuzerain sharing;
    f.orders.turn = f.turn;
    check(sharing.Initialize({}) && sharing.Apply(f.orders, groups) && sharing.Remove(f.orders, groups) &&
          f.game.GetSharesSuzerainTurn(0, 1) == -1, "missing alliance interface succeeds without a write");
    check(sharing.Initialize(source) && sharing.owner == source && sharing.Apply(f.orders, groups) &&
          f.game.GetSharesSuzerainTurn(0, 1) == f.turn && current.Test() == Met,
          "effect owner supplies the two sharing players");
    f.r.allied.Emit(f.a, f.c, 0);
    check(!current.IsMet(), "only the live suzerain's alliances trigger a refresh");
    f.r.allied.Emit(f.b, f.c, 0);
    check(current.IsMet(), "shared suzerain");
    f.orders.turn = ++f.turn;
    check(sharing.Remove(f.orders, groups) && calls == 4 && !f.game.SharesSuzerain(0, 1) &&
          f.game.GetSharesSuzerainTurn(1, 0) == f.turn, "removal queries owner again and uses current turn");
    f.r.ended.Emit(f.a, f.b, 0);
    check(!current.IsMet(), "sharing ended");
    f.game.SetSharesSuzerain(0, 1, true, f.turn);
    f.r.leveled.Emit(f.b, f.a, 2);
    check(current.IsMet(), "level event");
    f.params.subject = std::make_shared<ModifierObject>(4);
    check(current.Initialize(f.params) && current.Test() == NeverMet, "minor cannot qualify");
    f.params.subject.reset();
    check(current.Initialize(f.params) && current.Test() == NeverMet, "missing subject");
}

void types() {
    Fixture f;
    f.configuration.slots[3].leader = 77;
    f.configuration.slots[4].leader = 78;
    f.envoys.inherited_leader = [](std::uint32_t hash) -> std::optional<Int> {
        if (hash == 77 || hash == 78) return 6;
        return std::nullopt;
    };
    PlayerIsSuzerainXType two(f.q, f.envoys, 6, 2 * 256), zero(f.q, f.envoys, 5);
    check(two.Initialize(f.params) && zero.Initialize(f.params) && !zero.IsMet() && !two.IsMet(),
          "zero still requires a suzerain");
    f.levy[3].suzerain = 0;
    f.envoys.token.Emit(f.b, f.y, 1, -1, false);
    check(zero.IsMet() && !two.IsMet(), "unrelated token refreshes all minor counts");
    f.levy[4].suzerain = 0;
    two.OnPlayerGaveInfluenceToken(f.b, f.x);
    check(two.IsMet(), "inherited leader type");
    f.configuration.slots[4].leader = 99;
    check(two.Test() == NotMet, "unknown leader");
    f.configuration.slots[4].leader = 77;
    f.orders.alive.pop_back();
    check(two.Test() == NotMet, "dead minor excluded");
}

void unique_bonus() {
    Fixture f;
    PlayerIsSuzerainBonusEnabled enabled(f.q, f.envoys);
    check(enabled.Initialize(f.params) && enabled.Test() == Met, "enabled");
    f.orders.players.at(3).unique_bonus_disabled = 2;
    f.envoys.disabled.Emit(nullptr, true);
    f.envoys.disabled.Emit(&f.a, true);
    check(enabled.IsMet(), "unrelated change ignored");
    f.envoys.disabled.Emit(&f.x, false);
    check(!enabled.IsMet(), "live disable count");
    f.orders.players.at(3).unique_bonus_disabled = 0;
    enabled.OnPlayerSuzerainUniqueBonusDisableChanged(&f.x, true);
    check(enabled.IsMet(), "reenabled");
    influence::AdjustPlayerSuzerainBonusDisabled disable;
    std::vector<bool> states;
    f.orders.signals.unique_bonus = [&](Int player, bool disabled) {
        f.envoys.disabled.Emit(f.views[player], disabled);
        states.push_back(enabled.IsMet());
    };
    check(disable.Initialize() && disable.SupportsRemove() && disable.Apply(f.orders, 3) &&
          disable.Apply(f.orders, 3) && disable.Remove(f.orders, 3) && !enabled.IsMet() &&
          disable.Remove(f.orders, 3) && enabled.IsMet() && disable.Remove(f.orders, 3) &&
          f.orders.players.at(3).unique_bonus_disabled == -1 &&
          states == std::vector<bool>{false, false, false, true, true},
          "stacked disable effects notify the live requirement on every signed count change");
    f.params.context.reset();
    check(enabled.Initialize(f.params) && enabled.Test() == NeverMet, "missing player");
}

void competition() {
    Fixture f;
    f.params.context = std::make_shared<ModifierObject>(1);
    PlayerCompetingMinors half(f.q, f.envoys, 50 * 256 + 255), any(f.q, f.envoys);
    PlayerNotCompetingMinors separate(f.q, f.envoys);
    check(half.Initialize(f.params) && any.Initialize(f.params) && separate.Initialize(f.params) &&
          !half.IsMet() && !any.IsMet() && separate.IsMet(), "no investment");
    auto& x = f.orders.players.at(3);
    x.received[0] = 2;
    f.envoys.token.Emit(f.a, f.x, 2, 0, false);
    check(!any.IsMet() && separate.IsMet(), "context needs tokens");
    x.received[1] = 4;
    f.envoys.token.Emit(f.b, f.x, 4, 1, true);
    check(!any.IsMet() && any.Test() == Met && separate.IsMet() && separate.Test() == NotMet,
          "context token changes leave cached result untouched");
    f.envoys.token.Emit(f.a, f.y, 1, 0, true);
    check(!half.IsMet() && any.IsMet() && !separate.IsMet(), "strict half and any recipient");
    x.virtual_tokens[0] = 1;
    half.OnPlayerGaveInfluenceToken(f.a, f.x, 1);
    check(half.IsMet(), "virtual tokens count");
    x.virtual_tokens[0] = 0;
    x.received[1] = 3;
    check(half.Test() == Met, "truncate percent product");
    x.received[1] = 1 << 30;
    x.received[0] = 0;
    check(half.Test() == Met && separate.Test() == Met, "signed 32-bit product wraps before division");
    x.received[1] = x.received[0] = 3;
    x.kind = influence::Kind::free_cities;
    check(half.Test() == NotMet && separate.Test() == NotMet, "free cities only in wider scan");
    x.kind = influence::Kind::barbarian;
    separate.OnPlayerGaveInfluenceToken(f.a, f.x, -1);
    check(separate.IsMet(), "barbarians excluded");
    x.kind = influence::Kind::minor;
    f.params.context = std::make_shared<ModifierObject>(3);
    x.received[3] = 1;
    check(any.Initialize(f.params) && !any.IsMet() && separate.Initialize(f.params) &&
          !separate.IsMet(), "only competing skips the context's own row");
    f.orders.alive.clear();
    check(half.Test() == NotMet && separate.Test() == Met, "empty roster");
}

void involvement() {
    Fixture f;
    PlayerConqueringAllyingMinors involved(f.q, f.envoys);
    PlayerNotInvolvedMinors clear(f.q, f.envoys);
    check(involved.Initialize(f.params) && clear.Initialize(f.params) &&
          !involved.IsMet() && clear.IsMet(), "neither war nor occupation nor suzerainty");
    auto& kind = f.orders.players.at(3).kind;
    auto& war = f.game.war_types[f.game.index(0, 3)];
    war = 0;
    f.r.war.Emit(f.b, f.x, 0, false);
    check(!involved.IsMet() && clear.IsMet() && f.envoys.HasActiveDOWOnMinor(0),
          "war between others ignored");
    f.r.war.Emit(f.x, f.a, 0, true);
    check(involved.IsMet() && !clear.IsMet(), "defender also qualifies");
    for (auto excluded : {influence::Kind::major, influence::Kind::barbarian, influence::Kind::free_cities}) {
        kind = excluded;
        check(!f.envoys.HasActiveDOWOnMinor(0), "war status excludes special civilizations");
    }
    kind = influence::Kind::other;
    check(f.envoys.HasActiveDOWOnMinor(0), "war excludes only three kinds");
    war = -1;
    f.r.peace.Emit(f.x, f.c);
    check(involved.IsMet() && !clear.IsMet(), "peace between others ignored");
    f.r.peace.Emit(f.a, f.x);
    check(!involved.IsMet() && clear.IsMet(), "peace refresh");
    kind = influence::Kind::free_cities;
    f.levy[3].suzerain = 0;
    f.envoys.token.Emit(f.c, f.x, 1, 2, false);
    check(!involved.IsMet() && clear.IsMet(), "recipient alone does not trigger");
    f.envoys.token.Emit(f.a, f.y, -1, 1, false);
    check(involved.IsMet() && !clear.IsMet(), "suzerain scan includes free cities");
    kind = influence::Kind::barbarian;
    involved.OnPlayerGaveInfluenceToken(f.a, f.y, 0);
    clear.OnPlayerGaveInfluenceToken(f.a, f.y, 0);
    check(!involved.IsMet() && clear.IsMet(), "barbarian suzerainty ignored");
    f.levy[3].suzerain = -1;
    found_city::Player towns;
    religion::PlayerReligion religion{0};
    auto& city = towns.cities.try_emplace(4, WorkerCityID{0, 4}, religion).first->second;
    f.game.sources[0].cities = &towns;
    for (Int original : {0, 1, 3}) {
        city.identity.original_owner = original;
        check(!f.envoys.HasConqueredMinor(0), "own city, major and barbarian ignored");
    }
    kind = influence::Kind::free_cities;
    f.orders.alive = {0, 1, 2, 4};
    check(f.envoys.HasConqueredMinor(0), "original owner can be defeated");
    f.game.sources[0].roster = &f.players[0];
    check(!f.envoys.HasConqueredMinor(0), "city outside live roster");
    f.players[0].city_order.push_back(4);
    involved.OnWarDeclared(f.a, f.b, 0);
    clear.OnWarDeclared(f.a, f.b, 0);
    check(involved.IsMet() && !clear.IsMet(), "captured noncapital counts");
    f.players[0].city_order.clear();
    involved.OnPeaceDeclared(f.b, f.a);
    clear.OnPeaceDeclared(f.b, f.a);
    check(!involved.IsMet() && clear.IsMet(), "losing last captured city");
}

void protection() {
    Fixture f;
    Treasury treasury{3};
    congress::Player congress;
    stats::Stats stats{treasury, congress};
    f.envoys.statistics = [&](Int player) { return player == 3 ? &stats : nullptr; };
    PlayerCityStateProtector bounded(f.q, f.envoys, {511, 2 * 256});
    PlayerCityStateProtector unbounded(f.q, f.envoys, {5 * 256, 0, true, true});
    check(bounded.Initialize(f.params) && !bounded.IsMet() &&
          unbounded.Initialize(f.params) && unbounded.IsMet(), "independent bounds");
    stats.history.observations.wars[0] = 1;
    f.r.started.Emit(&f.a);
    check(!bounded.IsMet(), "only context turn");
    f.r.started.Emit(&f.x);
    check(bounded.IsMet(), "inclusive lower");
    stats.history.observations.wars[0] = 2;
    check(bounded.Test() == Met, "inclusive upper");
    stats.history.observations.wars[0] = 3;
    bounded.OnTurnStarted(f.x);
    check(!bounded.IsMet() && unbounded.Test() == Met, "above upper");
    f.params.subject = f.params.context;
    check(unbounded.Initialize(f.params) && !unbounded.IsMet(), "self excluded");
}

void lahore() {
    Fixture f;
    auto def = std::make_shared<Definition>();
    def->arguments = {{"LeaderType", "LEADER_MINOR_CIV_LAHORE"}};
    f.params.definition = def;
    const auto lahore = initialization::MakeHash("LEADER_MINOR_CIV_LAHORE");
    f.configuration.leaders = {{lahore, 7}, {77, 8}};
    f.configuration.slots[3].leader = 77;
    f.configuration.slots[4].leader = lahore;
    f.levy[3].suzerain = 0;
    f.levy[4].suzerain = 1;
    f.envoys.inherited_leader = [](auto) { return 7; };
    {
        PlayerIsSuzerainOfX leaf(f.q, f.envoys);
        check(leaf.Initialize(f.params) && leaf.OnInitialize(f.params) && leaf.Test() == NotMet,
              "match exact leader and suzerain on the same minor");
        f.levy[4].suzerain = 0;
        f.envoys.token.Emit(f.b, f.x, 1, -1, false);
        check(leaf.IsMet(), "even an unrelated token invalidates");
        f.orders.alive.pop_back();
        leaf.OnPlayerGaveInfluenceToken(f.a, f.y);
        check(!leaf.IsMet(), "exclude dead minor");
        f.orders.alive.push_back(4);
        f.params.context = f.params.subject;
        f.params.subject = std::make_shared<ModifierObject>(99);
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "unresolved player blocks context fallback");
        f.params.subject.reset();
        check(leaf.Initialize(f.params) && leaf.IsMet(), "missing interface falls back to context");
        f.configuration.leaders.erase(lahore);
        check(leaf.Test() == NotMet, "unresolved configured leader");
        def->arguments.clear();
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing leader is not a wildcard");
        f.params.context.reset();
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "neither object exposes player");
    }
    check(f.envoys.token.Empty(), "disconnect token handler");
}

void test_constructors() {
    Fixture f;
    c6::test::CheckFreshRequirement(PlayerIsSuzerainOfX(f.q, f.envoys));
    check(PlayerIsSuzerainOfX::GetTypeName() == "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X", "requirement type");
    using c6::test::CheckFreshRequirement;
    CheckFreshRequirement(PlayerCityStateProtector(f.q, f.envoys));
    CheckFreshRequirement(PlayerCompetingMinors(f.q, f.envoys));
    CheckFreshRequirement(PlayerConqueringAllyingMinors(f.q, f.envoys));
    CheckFreshRequirement(PlayerHasGivenInfluenceTokens(f.q, f.envoys));
    CheckFreshRequirement(PlayerIsSuzerain(f.q, f.envoys));
    CheckFreshRequirement(PlayerIsSuzerainXType(f.q, f.envoys, 1));
    CheckFreshRequirement(PlayerNotCompetingMinors(f.q, f.envoys));
    CheckFreshRequirement(PlayerNotInvolvedMinors(f.q, f.envoys));
    CheckFreshRequirement(PlayerIsSuzerainBonusEnabled(f.q, f.envoys));
}

} // namespace

int main() try {
    lahore();
    test_constructors();
    shared();
    tokens();
    suzerain();
    types();
    unique_bonus();
    competition();
    involvement();
    protection();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCityStateProtector
// XP2 test 0x237c560
void test_0x237c560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c560";
}
// XP2 test 0x237c5c0
void test_0x237c5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c5c0";
}
// XP2 test 0x237c360
void test_0x237c360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c360";
}
// XP2 test 0x237c370
void test_0x237c370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCompetingMinors
// XP2 test 0x23b8d70
void test_0x23b8d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8d70";
}
// XP2 test 0x23b8dd0
void test_0x23b8dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8dd0";
}
// XP2 test 0x23b8c20
void test_0x23b8c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8c20";
}
// XP2 test 0x23b8c30
void test_0x23b8c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerConqueringAllyingMinors
// XP2 test 0x23b9150
void test_0x23b9150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b9150";
}
// XP2 test 0x23b9200
void test_0x23b9200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b9200";
}
// XP2 test 0x23b8f60
void test_0x23b8f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8f60";
}
// XP2 test 0x23b8f70
void test_0x23b8f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b8f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGivenInfluenceTokens
// XP2 test 0x23bd3c0
void test_0x23bd3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd3c0";
}
// XP2 test 0x23bd420
void test_0x23bd420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd420";
}
// XP2 test 0x23bd270
void test_0x23bd270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd270";
}
// XP2 test 0x23bd280
void test_0x23bd280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bd280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerain
// XP2 test 0x23c0870
void test_0x23c0870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0870";
}
// XP2 test 0x23c0940
void test_0x23c0940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0940";
}
// XP2 test 0x23c0610
void test_0x23c0610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0610";
}
// XP2 test 0x23c0620
void test_0x23c0620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainBonusEnabled
// XP2 test 0x23f3d20
void test_0x23f3d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3d20";
}
// XP2 test 0x23f3d80
void test_0x23f3d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3d80";
}
// XP2 test 0x23f3c50
void test_0x23f3c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3c50";
}
// XP2 test 0x23f3c60
void test_0x23f3c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainXType
// XP2 test 0x23c0c90
void test_0x23c0c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0c90";
}
// XP2 test 0x23c0d00
void test_0x23c0d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0d00";
}
// XP2 test 0x23c0b00
void test_0x23c0b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0b00";
}
// XP2 test 0x23c0b10
void test_0x23c0b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotCompetingMinors
// XP2 test 0x23c17d0
void test_0x23c17d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c17d0";
}
// XP2 test 0x23c1830
void test_0x23c1830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1830";
}
// XP2 test 0x23c1700
void test_0x23c1700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1700";
}
// XP2 test 0x23c1710
void test_0x23c1710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotInvolvedMinors
// XP2 test 0x23c1bb0
void test_0x23c1bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1bb0";
}
// XP2 test 0x23c1c60
void test_0x23c1c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c1c60";
}
// XP2 test 0x23c19c0
void test_0x23c19c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c19c0";
}
// XP2 test 0x23c19d0
void test_0x23c19d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c19d0";
}
#endif // XP2 scaffold
