#include "c6/religion_requirements.hpp"
#include "c6/turn.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using religion::Id;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }

struct Fixture : religion::Effects {
    Map map{8, 8, false, false};
    world::Religion world;
    religion::GameReligion game{map, *this};
    ReligionSignals signals;
    religion::PlayerReligion a{0}, b{1}, minor{62}, last{63};
    City city{3, 0};
    religion::CityView v1{city, a, {1, 1}}, v2{city, a, {1, 2}}, v3{city, b, {2, 3}};
    religion::CityReligion first{&v1}, second{&v2}, foreign{&v3};
    std::array<religion::CityReligion*, 3> cities{&first, &second, &foreign};
    ReligionCity one{70, &first}, two{71, &second}, other{70, &foreign};
    Object belief = object(286), religion_key = object(80), town = object(81), team = object(82);
    Object receiver = object(0), founder = object(1);
    ReligionKey key{1, 3};
    std::array<Id, 2> members{62, 1};
    ReligionQueries queries{
        signals, world, &game, 10,
        [](const Object& o) -> std::optional<Id> {
            if (!o || o->instance_id >= 64) return {};
            return o->instance_id;
        },
        [&](Id id) -> const religion::PlayerReligion* {
            for (auto* p : {&a, &b, &minor, &last}) if (p->id == id) return p;
            return nullptr;
        },
        [&](const Object& o) { return o == town ? &one : nullptr; },
        [&](const Object& o) { return o == religion_key ? std::optional{key} : std::nullopt; },
        [&](const Object& o) { return o == belief ? std::optional{15} : std::nullopt; },
        [&](const Object& o) -> std::span<const Id> {
            if (o == team) return members;
            return {};
        }
    };
    Fixture() {
        game.ever_alive_cities = cities;
        game.alive_cities = cities;
    }
    Parameters params(Object context, Object subject) {
        return {std::make_shared<Definition>(), context, subject};
    }
    void add_religion(Id type = 3) { game.religions.Edit().push_back({type, 1, {2, 3}, false, 8}); }
    void CityChangedReligion(religion::CityReligion& row, Id old, Id current) override {
        for (auto* c : {&one, &two, &other})
            if (c->faith == &row) signals.conversion.Emit(c, old, current);
    }
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
};

void pantheons() {
    Fixture f;
    f.a.SetPantheon(15, f.world);
    // pantheon-callbacks-after.json, leaf states and enclosing set states.
    struct Row { Id player, leaf, set; };
    constexpr Row recorded[]{{0, 0, 0}, {1, 1, 1}, {62, 1, 1}, {63, 1, 1}};
    for (const auto row : recorded) {
        auto leaf = std::make_shared<PlayerHasPantheon>(f.queries);
        const auto subject = object(row.player);
        check(leaf->Initialize(f.params(f.belief, subject)) && leaf->Test() == row.leaf &&
              leaf->GetState() == row.leaf, "recorded pantheon leaf");
        TestAll all;
        auto def = std::make_shared<SetDefinition>();
        def->members = {"player_has_pantheon"};
        check(all.Initialize({def, f.belief, subject, [&](auto&&...) { return leaf; }}) &&
              all.GetState() == row.set, "recorded pantheon set");
    }

    PlayerHasPantheon player{f.queries};
    CityFollowsPantheon city{f.queries};
    check(player.Initialize(f.params(f.belief, f.receiver)) &&
          city.Initialize(f.params(f.belief, f.town)) && city.Test() == Met, "active pantheon");
    f.a.SetPantheon(7, f.world);
    f.signals.pantheon.Emit(&f.other, 9, 10);
    check(player.IsMet() && !city.IsMet(), "city ID alone matches despite foreign owner");
    f.signals.pantheon.Emit(&f.two, 9, 10);
    check(!player.IsMet() && !city.IsMet(), "player uses owner and ignores both belief parameters");
    f.a.SetPantheon(15, f.world);
    player.OnCityChangedPantheon(&f.one, 7, 15);
    city.OnCityChangedPantheon(&f.one, 7, 15);
    check(player.IsMet() && city.IsMet(), "direct pantheon invalidation");
    check(player.Initialize(f.params(f.belief, object(9))) && player.Test() == NotMet &&
          city.Initialize(f.params({}, f.town)) && city.Test() == NotMet, "missing interfaces");
}

void city_religion() {
    Fixture f;
    f.add_religion();
    CityFollowsReligion by_type{f.queries}, by_founder{f.queries};
    check(by_type.Initialize(f.params(f.religion_key, f.town)) &&
          by_founder.Initialize(f.params(f.founder, f.town)), "city conditions");
    f.a.SetGainsAllFollowerBeliefs(true);
    f.first.entries.push_back({3, 1, 50 * 256});
    f.signals.conversion.Emit(&f.two, -1, 3);
    check(!by_type.IsMet(), "different city ID");
    f.signals.conversion.Emit(&f.other, -1, 3);
    check(by_type.IsMet() && !by_founder.IsMet(), "minority followers apply only to religion interface");
    f.a.SetGainsAllFollowerBeliefs(false);
    check(by_type.Test() == NotMet, "without modifier require majority");
    f.first.majority = 3;
    by_founder.OnCityChangedReligion(&f.one, -1, 3);
    check(by_founder.IsMet() && by_type.Test() == Met, "player and religion match");
    f.one.faith = nullptr;
    check(by_founder.Test() == NotMet && by_type.Test() == NotMet, "missing city");
}

void founders() {
    Fixture f;
    auto p = f.params(f.receiver, f.founder);
    FoundedNoReligion context{f.queries};
    PlayerFoundedNoReligion subject{f.queries};
    PlayerFoundedReligionWithBelief belief{f.queries, 7};
    check(context.Initialize(p) && subject.Initialize(p) && belief.Initialize(p) &&
          subject.Test() == Met && context.Test() == Met && belief.Test() == NotMet,
          "before founding");
    f.add_religion();
    f.signals.founded.Emit(62, 11);
    check(context.GetState() == Met && subject.GetState() == NeverMet, "subject only, any founding");
    f.game.religions.Edit().push_back({0, 0, {1, 1}});
    context.OnReligionFounded(1, 3);
    subject.OnReligionFounded(1, 3);
    check(context.GetState() == NeverMet, "type zero counts as founded");
    f.game.religions.Edit().front().beliefs = {2, 7};
    f.signals.belief_added.Emit(1, 3, 2);
    check(!belief.IsMet(), "unrelated belief");
    f.signals.belief_added.Emit(62, 0, 7);
    check(belief.IsMet(), "matching belief only");
    f.queries.game = nullptr;
    belief.OnBeliefAddedToReligion(1, 3, 7);
    check(!belief.IsMet(), "game missing");
    f.queries.game = &f.game;
    check(subject.Initialize(f.params({}, {})) && context.Initialize(f.params({}, {})) &&
          subject.Test() == Met && context.Test() == Met, "missing subject or context");

    PlayerIsReligionFounder founder{f.queries};
    check(founder.Initialize(f.params(f.religion_key, f.founder)) && founder.Test() == AlwaysMet,
          "native founder");
    check(f.b.IsReligionCreatedBy(3, 1, f.game) && !f.b.IsReligionCreatedBy(3, 2, f.game) &&
          !f.b.IsReligionCreatedBy(4, 1, f.game) && !f.last.IsReligionCreatedBy(3, 1, f.game),
          "type and founder must both match");
    check(founder.Initialize(f.params(f.religion_key, f.receiver)) && founder.Test() == NeverMet,
          "different owner");
    f.a.SetFounderBeliefOfMajorityReligion(true);
    f.first.majority = 3;
    check(founder.Test() == NeverMet, "half is insufficient");
    f.second.majority = 3;
    check(founder.Test() == AlwaysMet, "majority founder benefit");
    f.a.SetFounderBeliefOfMajorityReligion(false);
    check(founder.Test() == NeverMet, "founder benefit disabled");
}

void majorities() {
    Fixture f;
    f.add_religion();
    PlayerFoundedOurReligion founded{f.queries};
    PlayerMajorityReligionIsOwner team{f.queries};
    check(founded.Initialize(f.params(f.receiver, f.founder)) &&
          team.Initialize(f.params(f.team, f.receiver)), "majority subscriptions");
    f.first.majority = f.second.majority = 3;
    f.signals.conversion.Emit(nullptr, 2, 3);
    f.signals.conversion.Emit(&f.other, 2, 3);
    check(!team.IsMet() && !founded.IsMet(), "unrelated owner");
    f.signals.conversion.Emit(&f.one, 2, 4);
    check(team.IsMet() && !founded.IsMet(), "founder filter but unconditional team retest");
    f.signals.conversion.Emit(&f.one, 2, 3);
    check(founded.IsMet(), "matching current religion");
    f.members[1] = 0;
    team.OnCityChangedReligion(&f.one, 2, 3);
    check(!team.IsMet(), "founder outside owner team");
    f.second.majority = -1;
    founded.OnCityChangesReligion(&f.two, 3, -1);
    check(!founded.IsMet() && team.Test() == NotMet, "matching outgoing religion");
    f.game.religions.Edit().clear();
    check(founded.Test() == NotMet, "both absent do not match");
}

void reception() {
    Fixture f;
    const auto p = f.params(f.receiver, f.founder);
    PlayerReligionReceived yes{f.queries};
    PlayerReligionNotReceived no{f.queries, 3 * 256 + 255};
    check(yes.Initialize(p) && no.Initialize(p) && !yes.IsMet() && !no.IsMet(), "no founder");
    f.add_religion(0);
    check(yes.Test() == NotMet && no.Test() == NotMet, "pantheon ignored");
    f.game.religions.Edit().front().type = 3;
    check(no.Test() == NotMet, "delay pending");
    f.queries.turn = 11;
    check(no.Test() == Met && !no.IsMet(), "whole delay reached, no turn subscription");
    f.foreign.majority = 3;
    f.signals.conversion.Emit(&f.other, 1, 3);
    check(!no.IsMet() && !yes.IsMet(), "founder city ignored");
    f.signals.conversion.Emit(&f.one, -1, 2);
    check(no.IsMet() && !yes.IsMet(), "context city triggers retest");
    f.second.AddReligiousPressure(3, 25600, 1, f.game);
    check(!no.IsMet() && yes.IsMet() && f.a.GetReligionInMajorityOfCities(f.game) == -1,
          "single city conversion received through live signal");
    f.second.majority = -1;
    yes.OnCityChangedReligion(&f.two, 3, -1);
    no.OnCityChangedReligion(&f.two, 3, -1);
    check(no.IsMet() && !yes.IsMet(), "conversion lost");
    f.queries.turn = 7;
    PlayerReligionNotReceived negative{f.queries, -1};
    check(negative.Initialize(p) && negative.Test() == Met, "negative Q8 shift");
}
} // namespace

int main() {
    try {
        pantheons();
        city_religion();
        founders();
        majorities();
        reception();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsPantheon
// XP2 test 0x24fe310
void test_0x24fe310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24fe310";
}
// XP2 test 0x2374c10
void test_0x2374c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374c10";
}
// XP2 test 0x2374c70
void test_0x2374c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374c70";
}
// XP2 test 0x2374b40
void test_0x2374b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374b40";
}
// XP2 test 0x2374b50
void test_0x2374b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsReligion
// XP2 test 0x24fed20
void test_0x24fed20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24fed20";
}
// XP2 test 0x2374e40
void test_0x2374e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374e40";
}
// XP2 test 0x2374ea0
void test_0x2374ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374ea0";
}
// XP2 test 0x2374d70
void test_0x2374d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374d70";
}
// XP2 test 0x2374d80
void test_0x2374d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::FoundedNoReligion
// XP2 test 0x250dbb0
void test_0x250dbb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x250dbb0";
}
// XP2 test 0x2379ce0
void test_0x2379ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379ce0";
}
// XP2 test 0x2379d40
void test_0x2379d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379d40";
}
// XP2 test 0x2379c10
void test_0x2379c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379c10";
}
// XP2 test 0x2379c20
void test_0x2379c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedNoReligion
// XP2 test 0x25bf5f0
void test_0x25bf5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bf5f0";
}
// XP2 test 0x23bafc0
void test_0x23bafc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bafc0";
}
// XP2 test 0x23bb020
void test_0x23bb020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bb020";
}
// XP2 test 0x23baef0
void test_0x23baef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23baef0";
}
// XP2 test 0x23baf00
void test_0x23baf00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23baf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedOurReligion
// XP2 test 0x251d240
void test_0x251d240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x251d240";
}
// XP2 test 0x237efe0
void test_0x237efe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237efe0";
}
// XP2 test 0x237f040
void test_0x237f040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f040";
}
// XP2 test 0x237ef10
void test_0x237ef10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237ef10";
}
// XP2 test 0x237ef20
void test_0x237ef20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedReligionWithBelief
// XP2 test 0x251da50
void test_0x251da50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x251da50";
}
// XP2 test 0x237f300
void test_0x237f300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f300";
}
// XP2 test 0x237f360
void test_0x237f360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f360";
}
// XP2 test 0x237f1d0
void test_0x237f1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f1d0";
}
// XP2 test 0x237f1e0
void test_0x237f1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237f1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasPantheon
// XP2 test 0x2528cb0
void test_0x2528cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2528cb0";
}
// XP2 test 0x2384d70
void test_0x2384d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2384d70";
}
// XP2 test 0x2384dd0
void test_0x2384dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2384dd0";
}
// XP2 test 0x2384c80
void test_0x2384c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2384c80";
}
// XP2 test 0x2384c90
void test_0x2384c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2384c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsReligionFounder
// XP2 test 0x24352c0
void test_0x24352c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24352c0";
}
// XP2 test 0x2530550
void test_0x2530550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2530550";
}
// XP2 test 0x2386be0
void test_0x2386be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386be0";
}
// XP2 test 0x2386bf0
void test_0x2386bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMajorityReligionIsOwner
// XP2 test 0x2532f10
void test_0x2532f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2532f10";
}
// XP2 test 0x23874b0
void test_0x23874b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23874b0";
}
// XP2 test 0x2387510
void test_0x2387510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387510";
}
// XP2 test 0x23873e0
void test_0x23873e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23873e0";
}
// XP2 test 0x23873f0
void test_0x23873f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23873f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionNotReceived
// XP2 test 0x2535f80
void test_0x2535f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2535f80";
}
// XP2 test 0x2388930
void test_0x2388930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388930";
}
// XP2 test 0x2388990
void test_0x2388990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388990";
}
// XP2 test 0x23887e0
void test_0x23887e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23887e0";
}
// XP2 test 0x23887f0
void test_0x23887f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23887f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionReceived
// XP2 test 0x2536790
void test_0x2536790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2536790";
}
// XP2 test 0x2388c20
void test_0x2388c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388c20";
}
// XP2 test 0x2388c80
void test_0x2388c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388c80";
}
// XP2 test 0x2388b50
void test_0x2388b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388b50";
}
// XP2 test 0x2388b60
void test_0x2388b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2388b60";
}
#endif // XP2 scaffold
