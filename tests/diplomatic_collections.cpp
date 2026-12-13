#include "c6/diplomatic_collections.hpp"
#include "c6/relations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
namespace col = c6::modifiers::collections;
using col::AllianceReference;
using Store = c6::congress::EmergencyStore;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }

struct Fixture {
    col::Roster data;
    Store store;
    c6::diplomacy::DiplomaticRelations game{4};
    col::DiplomaticRoster groups{data, store, game};
    col::Player p{object(1), 1}, q{object(2), 2}, other{object(3), 3};
    col::City a{object(4), {1, 10}, true}, b{object(5), {2, 10}, true};
    col::City ruins{object(6), {1, 11}, false, true}, outside{object(7), {3, 10}};
    col::District d{object(8), a.key}, e{object(9), b.key}, pending{object(10), a.key, false};
    col::District marked{object(11), b.key, true, true}, distant{object(12), outside.key};
    col::Unit u{object(13), 1}, v{object(14), 2}, lost{object(15), 1, true}, third{object(16), 3};
    Object pair = object(17), emergency = object(18);
    AllianceReference members{2, 1, 5};
    Store::Key key{2, 4, 10};
    std::vector<AllianceReference> references;

    Fixture() {
        p.cities = {&ruins, &a};
        q.cities = {&b};
        p.districts = {&d, &pending};
        q.districts = {&marked, &e};
        p.units = {&lost, &u};
        q.units = {&v};
        data.majors = {&p, nullptr, &other, &q};
        data.player = [this](Id id) {
            return id == 1 ? &p : id == 2 ? &q : id == 3 ? &other : nullptr;
        };
        data.player_id = [this](const Object& owner) -> std::optional<Id> {
            if (owner == p.object) return p.id;
            return {};
        };
        groups.alliance = [this](const Object& owner) -> std::optional<AllianceReference> {
            if (owner == pair) return members;
            return {};
        };
        groups.emergency = [this](const Object& owner) -> std::optional<Store::Key> {
            if (owner == emergency) return key;
            return {};
        };
        groups.alliance_object = [this](AllianceReference ref) {
            references.push_back(ref);
            return pair;
        };
        auto& row = store.entries.emplace_back();
        row.target = 2;
        row.type = 4;
        row.start = 10;
        row.members = {9, 1};
    }

    template<class T>
    void factory(std::string_view name, const Object& owner) {
        check(T::GetTypeName() == name, "type name");
        auto f = groups.Factory(99, name);
        check(f && f->type == 99 && std::dynamic_pointer_cast<T>(f->create(owner)), "factory");
    }
};

struct Events {
    std::vector<Id> ids;
    int changes = 0;
    explicit Events(SimpleCollection& c) {
        c.GetOnChanged().Subscribe([this] { ++changes; });
        c.GetOnItemsAddedOrRemoved().Subscribe([this](const Object& o, bool add) {
            ids.push_back((add ? 1 : -1) * o->GetInstanceId());
        });
    }
};

void items(SimpleCollection& c, const Objects& expected) {
    Objects out{object(-1)};
    check(c.Items(out) && out == expected, "ordered collection snapshot");
}

void factories() {
    Fixture f;
    f.factory<col::AllianceCities>("COLLECTION_ALLIANCE_CITIES", f.pair);
    f.factory<col::AllianceDistricts>("COLLECTION_ALLIANCE_DISTRICTS", f.pair);
    f.factory<col::AlliancePlayers>("COLLECTION_ALLIANCE_PLAYERS", f.pair);
    f.factory<col::AllianceTrainedUnits>("COLLECTION_ALLIANCE_TRAINED_UNITS", f.pair);
    f.factory<col::AllianceUnits>("COLLECTION_ALLIANCE_UNITS", f.pair);
    f.factory<col::EmergencyCapitalCities>("COLLECTION_EMERGENCY_CAPITAL_CITIES", f.emergency);
    f.factory<col::EmergencyCities>("COLLECTION_EMERGENCY_CITIES", f.emergency);
    f.factory<col::EmergencyDistricts>("COLLECTION_EMERGENCY_DISTRICTS", f.emergency);
    f.factory<col::EmergencyPlayers>("COLLECTION_EMERGENCY_PLAYERS", f.emergency);
    f.factory<col::EmergencyUnits>("COLLECTION_EMERGENCY_UNITS", f.emergency);
    f.factory<col::PlayerAlliances>("COLLECTION_PLAYER_ALLIANCES", f.p.object);
    check(!f.groups.Factory(1, "MISSING"), "unregistered collection");
    f.data.unit_created.Emit(f.u, nullptr);
    f.data.city_destroyed.Emit(f.a);
}

void alliances() {
    Fixture f;
    col::AllianceCities cities{f.groups};
    col::AllianceDistricts districts{f.groups};
    col::AlliancePlayers players{f.groups};
    col::AllianceUnits units{f.groups};
    col::AllianceTrainedUnits trained{f.groups};
    check(cities.Initialize(f.pair) && districts.Initialize(f.pair) && players.Initialize(f.pair) &&
          units.Initialize(f.pair) && trained.Initialize(f.pair), "alliance initializers");
    items(cities, {f.b.object, f.a.object});
    items(districts, {f.e.object, f.d.object});
    items(players, {f.q.object, f.p.object});
    items(units, {f.v.object, f.u.object});
    Objects out;
    check(trained.IsStreamingCollection() && !trained.GetItems(out), "streaming training");
    f.q.alive = false;
    items(units, {f.u.object});
    items(cities, {f.a.object});
    items(players, {f.p.object});
    items(districts, {f.e.object, f.d.object});
    Events c(cities), d(districts), p(players), u(units), t(trained);
    f.a.transferring = true;
    for (const auto* row : {&f.a, &f.b, &f.outside}) {
        f.data.built.Emit(*row, false);
        f.data.city_destroyed.Emit(*row);
    }
    for (const auto* row : {&f.distant, &f.pending, &f.marked}) {
        f.data.constructed.Emit(*row, true);
        f.data.district_destroyed.Emit(*row);
    }
    for (const auto* row : {&f.p, &f.q, &f.other}) {
        f.data.player_destroyed.Emit(*row);
        f.data.player_initialized.Emit(*row);
        f.data.revived.Emit(*row);
    }
    check(c.changes == 2 && d.changes == 4 && p.changes == 4, "live alliance filters");
    cities.OnCityBuildOrDestroyed(f.a);
    districts.OnDistrictBuiltOrDestroyed(f.d);
    players.OnPlayerRemovedFromOrAddedToGame(f.p);
    check(c.changes == 3 && d.changes == 5 && p.changes == 5, "direct refresh handlers");
    f.members.first = 8;
    items(units, {});
    items(players, {f.p.object});
    items(cities, {f.a.object});
    f.data.unit_initialized.Emit(f.u, &f.a);
    f.data.unit_created.Emit(f.v, nullptr);
    f.data.unit_created.Emit(f.third, &f.a);
    f.data.unit_destroyed.Emit(f.third);
    trained.OnUnitCreated(f.lost);
    units.OnUnitCreatedOrDestroyed();
    check(u.changes == 4 && t.ids == std::vector<Id>{14,15}, "training caches both player IDs");
    check(players.Initialize({}), "absent alliance interface");
    players.OnPlayerRemovedFromOrAddedToGame(f.other);
    check(p.changes == 6, "unbound refresh");
}

void emergencies() {
    Fixture f;
    col::EmergencyCapitalCities capitals{f.groups};
    col::EmergencyCities cities{f.groups};
    col::EmergencyDistricts districts{f.groups};
    col::EmergencyPlayers players{f.groups};
    col::EmergencyUnits units{f.groups};
    check(capitals.Initialize(f.emergency) && cities.Initialize(f.emergency) &&
          districts.Initialize(f.emergency) && players.Initialize(f.emergency) &&
          units.Initialize(f.emergency), "emergency initializers");
    items(capitals, {f.b.object, f.a.object});
    items(cities, {f.b.object, f.a.object});
    items(districts, {f.e.object, f.d.object});
    items(players, {f.q.object, f.p.object});
    items(units, {f.v.object, f.u.object});
    f.q.alive = false;
    f.ruins.capital = true;
    items(units, {f.u.object});
    items(capitals, {f.b.object, f.ruins.object});
    items(players, {f.q.object, f.p.object});
    check(cities.ObjectRelevant(&f.a) && cities.ObjectRelevant(&f.b) &&
          !cities.ObjectRelevant(&f.outside) && !cities.ObjectRelevant(nullptr) &&
          districts.ObjectRelevant(&f.marked) && !districts.ObjectRelevant(&f.distant) &&
          !districts.ObjectRelevant(nullptr), "target and membership");
    Events k(capitals), c(cities), d(districts), p(players), u(units);
    f.a.transferring = true;
    for (const auto* row : {&f.a, &f.b, &f.ruins, &f.outside}) {
        f.data.built.Emit(*row, true);
        f.data.city_destroyed.Emit(*row);
    }
    cities.OnCityBuilt(nullptr);
    cities.OnCityDestroyed(nullptr);
    cities.OnCityBuilt(&f.a);
    cities.OnCityDestroyed(&f.a);
    check(c.ids == std::vector<Id>{5,-5,-6,4,-4}, "city transfer and delayed death");
    for (const auto* row : {&f.pending, &f.marked, &f.distant, &f.d}) {
        f.data.constructed.Emit(*row, true);
        f.data.district_destroyed.Emit(*row);
    }
    districts.OnDistrictBuilt(&f.e);
    districts.OnDistrictDestroyed(&f.e);
    districts.OnDistrictBuilt(nullptr);
    districts.OnDistrictDestroyed(nullptr);
    check(d.ids == std::vector<Id>{-10,-11,8,-8,9,-9}, "district completion and deletion");
    f.data.capital_changed.Emit(f.outside);
    f.data.player_destroyed.Emit(f.other);
    f.data.player_destroyed.Emit(f.q);
    f.data.player_initialized.Emit(f.p);
    f.data.revived.Emit(f.q);
    capitals.OnPlayerCapitalCityChanged();
    capitals.OnPlayerRemovedFromGame();
    players.OnPlayerRemovedFromOrAddedToGame(f.p);
    check(k.changes == 5 && p.changes == 3, "global capital refresh and member changes");
    for (const auto* row : {&f.third, &f.lost, &f.v}) {
        f.data.unit_created.Emit(*row, nullptr);
        f.data.unit_destroyed.Emit(*row);
    }
    units.OnUnitCreated(f.u);
    units.OnUnitDestroyed(f.u);
    check(u.ids == std::vector<Id>{15,-15,14,-14,13,-13}, "unit notifications");
    f.key = {2, 4, 11};
    items(players, {});
    items(units, {});
    check(!cities.ObjectRelevant(&f.b), "start turn identifies the exact emergency");
    f.data.player_destroyed.Emit(f.p);
    check(p.changes == 3 && players.Initialize({}), "stale key");
    f.data.player_destroyed.Emit(f.other);
    check(p.changes == 4, "absent emergency interface");
}

void player_alliances() {
    Fixture f;
    col::PlayerAlliances alliances{f.groups};
    Objects out;
    check(!alliances.Initialize(f.pair) && !alliances.GetItems(out) &&
          alliances.Initialize(f.p.object), "player interface required");
    check(col::MakeAllianceReference(f.q, f.p, 5) == f.members, "preserve participant order");
    c6::diplomacy::PlayerDiplomacy first, second;
    first.player = 1;
    second.player = 2;
    f.game.players[1] = &first;
    f.game.players[2] = &second;
    f.game.effects.signal = [&](auto s, Id a, Id b, Id value) {
        f.groups.OnRelationSignal(s, a, b, value);
    };
    f.game.SetIsAllied(2, 1, 5, 10);
    check(f.references == std::vector<AllianceReference>{{2,1,5}}, "live declaration order");
    f.references.clear();
    items(alliances, {f.pair});
    Events events(alliances);
    f.groups.declared.Emit(f.q, f.other, 5);
    f.groups.declared.Emit(f.p, f.q, -1);
    f.groups.declared.Emit(f.q, f.p, 5);
    f.groups.ended.Emit(f.other, f.q, 3);
    f.groups.ended.Emit(f.p, f.q, -1);
    check(events.ids == std::vector<Id>{17,-17} &&
          f.references == std::vector<AllianceReference>{{1,2,5}, {2,1,5}, {1,2,-1}},
          "declaration ignores missing type and end forwards it");
    f.game.SetIsAllied(1, 2, -1, 11);
    check(events.ids == std::vector<Id>{17,-17,-17} && f.references.back() == AllianceReference{1,2,5},
          "live removal forwards the previous alliance type");
    items(alliances, {});
}
} // namespace

int main() try {
    factories();
    alliances();
    emergencies();
    player_alliances();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCities
// XP2 test 0x2561dc0
void test_0x2561dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2561dc0";
}
// XP2 test 0x2399200
void test_0x2399200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399200";
}
// XP2 test 0x2399270
void test_0x2399270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399270";
}
// XP2 test 0x23992a0
void test_0x23992a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23992a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceDistricts
// XP2 test 0x2563120
void test_0x2563120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2563120";
}
// XP2 test 0x2399a20
void test_0x2399a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399a20";
}
// XP2 test 0x2399a90
void test_0x2399a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399a90";
}
// XP2 test 0x2399ac0
void test_0x2399ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AlliancePlayers
// XP2 test 0x25639f0
void test_0x25639f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25639f0";
}
// XP2 test 0x2399eb0
void test_0x2399eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399eb0";
}
// XP2 test 0x2399f20
void test_0x2399f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399f20";
}
// XP2 test 0x2399f50
void test_0x2399f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceTrainedUnits
// XP2 test 0x2564e20
void test_0x2564e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2564e20";
}
// XP2 test 0x239abd0
void test_0x239abd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239abd0";
}
// XP2 test 0x239ac30
void test_0x239ac30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ac30";
}
// XP2 test 0x239ac60
void test_0x239ac60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ac60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceUnits
// XP2 test 0x25657c0
void test_0x25657c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25657c0";
}
// XP2 test 0x239ade0
void test_0x239ade0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ade0";
}
// XP2 test 0x239ae50
void test_0x239ae50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ae50";
}
// XP2 test 0x239ae80
void test_0x239ae80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ae80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCapitalCities
// XP2 test 0x2567210
void test_0x2567210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2567210";
}
// XP2 test 0x239b930
void test_0x239b930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b930";
}
// XP2 test 0x239b890
void test_0x239b890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b890";
}
// XP2 test 0x239b900
void test_0x239b900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCities
// XP2 test 0x2567b00
void test_0x2567b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2567b00";
}
// XP2 test 0x239bc40
void test_0x239bc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239bc40";
}
// XP2 test 0x239bcb0
void test_0x239bcb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239bcb0";
}
// XP2 test 0x239bce0
void test_0x239bce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyDistricts
// XP2 test 0x2568ca0
void test_0x2568ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2568ca0";
}
// XP2 test 0x239c5b0
void test_0x239c5b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239c5b0";
}
// XP2 test 0x239c620
void test_0x239c620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239c620";
}
// XP2 test 0x239c650
void test_0x239c650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239c650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyPlayers
// XP2 test 0x2569570
void test_0x2569570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2569570";
}
// XP2 test 0x239cbc0
void test_0x239cbc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239cbc0";
}
// XP2 test 0x239cc30
void test_0x239cc30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239cc30";
}
// XP2 test 0x239cc60
void test_0x239cc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239cc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyUnits
// XP2 test 0x256a790
void test_0x256a790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256a790";
}
// XP2 test 0x239da40
void test_0x239da40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239da40";
}
// XP2 test 0x239dab0
void test_0x239dab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239dab0";
}
// XP2 test 0x239dae0
void test_0x239dae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239dae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerAlliances
// XP2 test 0x256b060
void test_0x256b060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256b060";
}
// XP2 test 0x239e0d0
void test_0x239e0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239e0d0";
}
// XP2 test 0x239e140
void test_0x239e140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239e140";
}
// XP2 test 0x239e170
void test_0x239e170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239e170";
}
#endif // XP2 scaffold
