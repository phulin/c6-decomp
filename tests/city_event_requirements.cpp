#include "c6/city_event_requirements.hpp"
#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"

#include "c6/diplomacy_messages.hpp"
#include "c6/initialization.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/treaty_terms.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    diplomacy::DiplomaticRelations game{3};
    diplomacy::PlayerDiplomacy states[3];
    initialization::Player players[3];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]};
    const PlayerView* views[3]{&a, &b, &c};
    int turn = 20;
    int majors[3]{0, 1, 2};
    bool alive[3]{true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<int> { if (o) return o->instance_id; return {}; },
        [this](int id) { return id >= 0 && id < 3 ? views[id] : nullptr; }};
    RelationQueries r{game, turn, majors, [this](int id) { return alive[id]; }};
    deals::Treaties treaties{game, {}, {}, majors};
    deals::Context context;
    diplomacy::WarContext war{context};
    diplomacy::ProposalEffects promises{war};
    congress::EmergencyStore emergencies;
    city_transfer::Diplomacy history;
    religion::PlayerReligion faith{0};
    found_city::Record home{{0, 41}, faith}, abroad{{1, 43}, faith};
    CityEventSignals events{q, r, promises, emergencies,
        [this](const Object& o) -> std::optional<const found_city::Record*> {
            if (!o) return {};
            if (o->instance_id == 0) return &home;
            if (o->instance_id == 1) return &abroad;
            return nullptr;
        }};

    Fixture() {
        events.alliance = [](const Object&) { return std::pair{1, 2}; };
        game.sources[1].occupation = &history;
        states[0].alive_majors = {0, 1, 2};
        context.treaties = &treaties;
        context.turn = turn;
        for (int i : majors) {
            players[i].id = states[i].player = i;
            states[i].borders_closed_turn.fill(-1);
            game.players[i] = &states[i];
        }
    }

    template<class T> void registration(std::string_view name) {
        modifiers::RequirementSystem system;
        check(name == T::GetTypeName() && events.Register(system, 9, name), "leaf name");
        auto leaf = system.leaf_types.at(9).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "registered leaf type");
    }
};

void registration() {
    Fixture f;
    f.registration<CityOriginalOwner>("REQUIREMENT_CITY_IS_ORIGINAL_OWNER");
    f.registration<CityTransferTypeMatches>("REQUIREMENT_CITY_TRANSFER_TYPE_MATCHES");
    f.registration<FriendlyCityOccupied>("REQUIREMENT_CITY_OCCUPIED_FRIEND");
    f.registration<CityConverted>("REQUIREMENT_CITY_CONVERTED");
    f.registration<CityLiberated>("REQUIREMENT_CITY_LIBERATED");
    f.registration<CityOccupied>("REQUIREMENT_CITY_OCCUPIED");
    f.registration<CityOwnerAllyIsAtWar>("REQUIREMENT_CITY_OWNER_ALLY_AT_WAR");
    f.registration<CityRazed>("REQUIREMENT_CITY_RAZED");
    check(f.signals.occupied.Empty() && f.signals.last_occupied.Empty() && f.signals.built.Empty() &&
          f.signals.destroyed.Empty() && f.events.loyalty.Empty() && f.events.razed.Empty() &&
          f.events.liberated.Empty() && f.events.converted.Empty() && f.r.started.Empty() &&
          f.r.war.Empty() && f.r.peace.Empty(), "all handles released");
    modifiers::RequirementSystem system;
    check(!f.events.Register(system, 1, "UNKNOWN"), "unknown requirement");
}

void history() {
    Fixture f;
    CityOriginalOwner original(f.events);
    CityTransferTypeMatches matches(f.events);
    f.events.transfer_type = [](const Parameters&) { return "TRANSFER_TEST"; };
    f.home.identity.original_owner = 0;
    f.abroad.identity.original_owner = 0;
    f.home.transfer = initialization::MakeHash("TRANSFER_TEST");
    check(original.Initialize(f.params) && matches.Initialize(f.params) &&
          original.Test() == NeverMet && matches.Test() == NeverMet, "subject takes precedence");
    f.params.subject = std::make_shared<ModifierObject>(2);
    check(original.Initialize(f.params) && matches.Initialize(f.params) &&
          !original.IsMet() && !matches.IsMet(), "stale city blocks fallback");
    f.params.subject.reset();
    check(original.Initialize(f.params) && matches.Initialize(f.params) &&
          original.Test() == AlwaysMet && matches.Test() == AlwaysMet, "context fallback");
    f.home.key.owner = -1;
    check(original.IsMet() && matches.IsMet(), "frozen state");
    check(original.Initialize(f.params) && matches.Initialize(f.params) &&
          !original.IsMet() && !matches.IsMet(), "invalid owner");
    f.params.context.reset();
    check(original.Initialize(f.params) && !original.IsMet(), "missing interfaces");
}

void occupation() {
    Fixture f;
    using enum city_transfer::Step;
    CityOccupied owner(f.events), any(f.events);
    FriendlyCityOccupied friendly(f.events);
    check(owner.Initialize(f.params) && friendly.Initialize(f.params), "occupation init");
    f.events.only_owners_city = [](const Parameters&) { return false; };
    check(any.Initialize(f.params), "unrestricted init");
    f.history.SetOccupyingOriginalCity(1, true);
    check(any.Test() == NotMet, "ignore self");
    f.history.SetOccupyingOriginalCity(2, true);
    f.game.SetHasDeclaredFriendship(0, 2, true, f.turn);
    f.events.Forward(occupied, f.home, 2);
    f.r.started.Emit(&f.a);
    check(!any.IsMet() && !friendly.IsMet(), "ignore third party and context turn");
    f.events.Forward(occupied, f.abroad, 2);
    f.r.started.Emit(&f.b);
    check(any.IsMet() && !owner.IsMet() && friendly.IsMet(), "friend and unrestricted occupation");
    f.treaties.alive = std::span{f.majors}.first(2);
    check(any.Test() == NotMet, "nonliving original owner");
    f.history.SetOccupyingOriginalCity(0, true);
    f.events.Forward(last_occupied, f.abroad, 2);
    check(!owner.IsMet(), "owner event filter");
    f.events.Forward(last_occupied, f.abroad, 0);
    check(owner.IsMet(), "last city uses same callback");
    f.history.SetOccupyingOriginalCity(0, false);
    f.signals.built.Emit(&f.abroad.key, false);
    check(owner.IsMet(), "subject built ignored");
    f.signals.built.Emit(&f.home.key, true);
    check(!owner.IsMet(), "context built");
    f.history.SetOccupyingOriginalCity(0, true);
    f.events.loyalty.Emit(2, &f.home.key);
    check(!owner.IsMet(), "unrelated loyalty");
    f.events.loyalty.Emit(1, &f.home.key);
    check(owner.IsMet(), "previous subject");
    f.history.SetOccupyingOriginalCity(0, false);
    f.events.Forward(destroying, f.home, 0);
    check(owner.IsMet(), "context destruction ignored");
    f.events.Forward(destroying, f.abroad, 0);
    check(!owner.IsMet(), "subject destruction");
    f.history.SetOccupyingOriginalCity(2, false);
    friendly.OnPlayerTurnStart(&f.b);
    check(!friendly.IsMet(), "friend no longer occupied");
}

void decisions() {
    Fixture f;
    using enum city_transfer::Step;
    CityLiberated freed(f.events), any(f.events);
    CityRazed burned(f.events), unrestricted(f.events);
    check(freed.Initialize(f.params) && burned.Initialize(f.params), "default decision leaves");
    f.events.only_owners_city = [](const Parameters&) { return false; };
    check(any.Initialize(f.params) && unrestricted.Initialize(f.params), "wide decision leaves");
    f.history.ChangeNumCitiesLiberated(2, 1);
    check(freed.Test() == NotMet && any.Test() == NotMet, "unknown third party");
    f.game.SetHasMet(0, 2, f.turn);
    check(freed.Test() == AlwaysMet && any.Test() == AlwaysMet, "zero owner count scans met players");
    f.events.Forward(liberated, f.home, 2);
    check(!freed.IsMet() && !any.IsMet(), "wrong liberator");
    f.events.Forward(liberated, f.abroad, 1);
    check(!freed.IsMet() && any.IsMet(), "liberated city owner filter");
    f.history.ChangeNumCitiesLiberated(2, -1);
    f.history.ChangeNumCitiesLiberated(0, 1);
    f.events.Forward(liberated, f.home, 1);
    check(freed.GetState() == AlwaysMet && any.Test() == NotMet, "owner shortcut and self not met");
    f.history.ChangeNumCitiesRazed(2, 1);
    check(unrestricted.Test() == NotMet, "raze test always reads owner count");
    f.history.ChangeNumCitiesRazed(0, 1);
    f.events.Forward(razed, f.home, 0);
    check(!burned.IsMet() && !unrestricted.IsMet(), "wrong razer");
    f.events.Forward(razed, f.abroad, 2);
    check(!burned.IsMet() && unrestricted.IsMet(), "previous owner filter");
    f.events.Forward(razed, f.abroad, 0);
    check(burned.GetState() == AlwaysMet, "positive raze count");
}

void alliances() {
    Fixture f;
    CityOwnerAllyIsAtWar ally(f.events);
    check(ally.Initialize(f.params) && !ally.IsMet(), "ally starts at peace");
    f.game.war_types[f.game.index(2,0)] = 1;
    f.r.war.Emit(f.a, f.b, 1, false);
    check(!ally.IsMet() && ally.Test() == Met, "ignore unrelated declaration");
    f.r.war.Emit(f.a, f.c, 1, false);
    check(ally.IsMet(), "ally defending");
    f.game.war_types[f.game.index(2,0)] = -1;
    f.r.peace.Emit(f.c, f.a);
    check(!ally.IsMet(), "ally makes peace");
    f.events.alliance = [](const Object&) { return std::pair{2, 1}; };
    f.game.war_types[f.game.index(2,0)] = 1;
    check(ally.Initialize(f.params) && ally.IsMet(), "reverse pair");
    f.params.subject = f.params.context;
    CityOwnerAllyIsAtWar outsider(f.events);
    check(!outsider.Initialize(f.params), "unrelated city");
    f.events.alliance = {};
    check(!outsider.Initialize(f.params), "missing alliance");
}

void conversion() {
    Fixture f;
    CityConverted leaf(f.events);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "initial conversion");
    constexpr auto type = 0xef5ea8c1u;
    auto& record = f.states[0].promises[1][type];
    record.turn = f.turn - 1;
    bool called = false;
    auto disconnect = f.events.converted.Subscribe(
        [&](const PlayerView& actor, const PlayerView& recipient, const WorkerCityID& key) {
            check(&actor == &f.b && &recipient == &f.a && key == f.home.key &&
                  f.war.players[0].HasCityConvertedBy(1) && !record.broken &&
                  f.states[0].incursions.empty(), "signal after flag, before incursion and promise");
            called = true;
        });
    auto& emergency = f.emergencies.entries.emplace_back();
    emergency.members = {0};
    emergency.data_type = 0;
    emergency.data = {f.home.key.id};
    f.events.SetHasCityConvertedBy(0, 1, true, f.home.key);
    disconnect();
    check(called && !leaf.IsMet() && leaf.Test() == Met && record.broken &&
          record.broken_turn == f.turn && f.states[0].GetIncursionsSince(1, type, f.turn - 1) == 1,
          "same-city emergency suppresses invalidation only");
    emergency.data = {f.home.key.id + 1, f.home.key.id};
    f.events.converted.Emit(f.c, f.a, f.home.key);
    f.events.converted.Emit(f.b, f.a, f.abroad.key);
    check(!leaf.IsMet(), "wrong actor or city");
    f.game.war_types[f.game.index(1, 0)] = 1;
    f.events.converted.Emit(f.b, f.a, f.home.key);
    check(!leaf.IsMet(), "war suppresses refresh");
    f.game.war_types[f.game.index(1, 0)] = -1;
    f.events.converted.Emit(f.b, f.a, f.home.key);
    check(leaf.IsMet(), "only first emergency datum compared");
    f.events.SetHasCityConvertedBy(0, 1, false, f.home.key);
    check(!leaf.IsMet() && !f.war.players[0].HasCityConvertedBy(1) &&
          f.states[0].GetIncursionsSince(1, type, -1) == 1, "clearing still signals without incursion");
    emergency.data_type = 1;
    emergency.data = {f.home.key.id};
    f.events.SetHasCityConvertedBy(0, 1, true, f.home.key);
    check(leaf.IsMet(), "other emergency data kind");
    f.views[1] = nullptr;
    check(leaf.Test() == NotMet, "unresolved subject");
}
} // namespace

int main() {
    try {
        registration();
        history();
        occupation();
        decisions();
        alliances();
        conversion();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityConverted
// XP2 test 0x25a6240
void test_0x25a6240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a6240";
}
// XP2 test 0x23b00e0
void test_0x23b00e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b00e0";
}
// XP2 test 0x23b0140
void test_0x23b0140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0140";
}
// XP2 test 0x23b0020
void test_0x23b0020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityLiberated
// XP2 test 0x25acb20
void test_0x25acb20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25acb20";
}
// XP2 test 0x23b3620
void test_0x23b3620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3620";
}
// XP2 test 0x23b3680
void test_0x23b3680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3680";
}
// XP2 test 0x23b3510
void test_0x23b3510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOccupied
// XP2 test 0x25ad350
void test_0x25ad350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ad350";
}
// XP2 test 0x23b3b60
void test_0x23b3b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3b60";
}
// XP2 test 0x23b3c50
void test_0x23b3c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3c50";
}
// XP2 test 0x23b3850
void test_0x23b3850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOriginalOwner
// XP2 test 0x2434fe0
void test_0x2434fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434fe0";
}
// XP2 test 0x2505180
void test_0x2505180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2505180";
}
// XP2 test 0x23778e0
void test_0x23778e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23778e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOwnerAllyIsAtWar
// XP2 test 0x25adbd0
void test_0x25adbd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25adbd0";
}
// XP2 test 0x23b41a0
void test_0x23b41a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b41a0";
}
// XP2 test 0x23b4220
void test_0x23b4220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4220";
}
// XP2 test 0x23b3f80
void test_0x23b3f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityRazed
// XP2 test 0x25ae3f0
void test_0x25ae3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ae3f0";
}
// XP2 test 0x23b43e0
void test_0x23b43e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b43e0";
}
// XP2 test 0x23b4440
void test_0x23b4440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4440";
}
// XP2 test 0x23b42d0
void test_0x23b42d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b42d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityTransferTypeMatches
// XP2 test 0x2435000
void test_0x2435000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435000";
}
// XP2 test 0x2505970
void test_0x2505970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2505970";
}
// XP2 test 0x23779c0
void test_0x23779c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23779c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::FriendlyCityOccupied
// XP2 test 0x250e3c0
void test_0x250e3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x250e3c0";
}
// XP2 test 0x2379e90
void test_0x2379e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379e90";
}
// XP2 test 0x2379ef0
void test_0x2379ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379ef0";
}
// XP2 test 0x2379dd0
void test_0x2379dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379dd0";
}
#endif // XP2 scaffold
