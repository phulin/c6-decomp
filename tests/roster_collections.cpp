#include "c6/roster_collections.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
namespace col = c6::modifiers::collections;
using c6::WorkerCityID;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }

struct Fixture {
    col::Roster data;
    col::Player p{object(1), 1}, minor{object(2), 2, false, true, true, 1};
    col::Player dead{object(3), 3, true, false, false};
    col::Unit unit{object(4), 1}, lost{object(5), 1, true};
    col::Unit first{object(6), 2}, last{object(7), 2}, dying{object(8), 2, true};
    col::City a{object(9), {1, 4}, true}, b{object(10), {1, 5}};
    col::City foreign{object(11), {2, 4}, true}, ruins{object(12), {1, 6}, true, true};
    col::District one{object(13), a.key}, two{object(14), b.key}, other{object(15), foreign.key};
    col::District pending{object(16), a.key, false}, marked{object(17), a.key, true, true};
    col::Governor governor{object(18), 1}, rival{object(19), 2};
    const col::City* live = &a;

    Fixture() {
        p.cities = {&a, &ruins, &b};
        p.units = {&lost, &unit};
        p.districts = {&two, &pending, &one, &marked};
        p.governors = {&governor};
        a.districts = {nullptr, &one, &pending, &marked};
        minor.units = {&first, &dying, &last};
        minor.cities = {&foreign};
        minor.districts = {&other};
        data.alive = {&minor, &p};
        data.majors = {&dead, &p};
        data.minors = {&minor};
        data.player_id = [this](const Object& o) -> std::optional<Id> {
            if (o == p.object) return p.id;
            if (o == minor.object) return minor.id;
            return {};
        };
        data.player = [this](Id id) { return id == 1 ? &p : id == 2 ? &minor : nullptr; };
        data.city_id = [this](const Object& o) -> std::optional<WorkerCityID> {
            if (o == a.object) return a.key;
            return {};
        };
        data.city = [this](WorkerCityID key) { return key == a.key ? live : nullptr; };
    }

    template<class T>
    void factory(std::string_view expected, const Object& owner) {
        check(T::GetTypeName() == expected, "collection type name");
        auto f = data.Factory(100, expected);
        check(f && f->type == 100 && std::dynamic_pointer_cast<T>(f->create(owner)), "factory");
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
    const auto& p = f.p.object;
    const auto& a = f.a.object;
    f.factory<col::AllPlayers>("COLLECTION_ALL_PLAYERS", p);
    f.factory<col::AllUnits>("COLLECTION_ALL_UNITS", p);
    f.factory<col::AllCities>("COLLECTION_ALL_CITIES", p);
    f.factory<col::AllDistricts>("COLLECTION_ALL_DISTRICTS", p);
    f.factory<col::MajorPlayers>("COLLECTION_MAJOR_PLAYERS", p);
    f.factory<col::PlayerUnits>("COLLECTION_PLAYER_UNITS", p);
    f.factory<col::PlayerCities>("COLLECTION_PLAYER_CITIES", p);
    f.factory<col::PlayerDistricts>("COLLECTION_PLAYER_DISTRICTS", p);
    f.factory<col::PlayerGovernors>("COLLECTION_PLAYER_GOVERNORS", p);
    f.factory<col::PlayerCapitalCity>("COLLECTION_PLAYER_CAPITAL_CITY", p);
    f.factory<col::PlayerCityStateUnits>("COLLECTION_PLAYER_CITY_STATE_UNITS", p);
    f.factory<col::OwnerCity>("COLLECTION_OWNER_CITY", a);
    f.factory<col::CityDistricts>("COLLECTION_CITY_DISTRICTS", a);
    f.factory<col::CityTrainedUnits>("COLLECTION_CITY_TRAINED_UNITS", a);
    f.factory<col::PlayerTrainedUnits>("COLLECTION_PLAYER_TRAINED_UNITS", p);
    f.factory<col::PlayerBuiltCities>("COLLECTION_PLAYER_BUILT_CITIES", p);
    check(!f.data.Factory(1, "MISSING"), "unknown name");
    check(!f.data.Factory(1, "COLLECTION_CITY_DISTRICTS")->create(p), "no city interface");
    f.data.built.Emit(f.a, false);
    f.data.player_initialized.Emit(f.p);
}

void players() {
    Fixture f;
    col::AllPlayers all{f.data};
    col::MajorPlayers majors{f.data};
    col::PlayerGovernors governors{f.data};
    check(all.Initialize({}) && majors.Initialize({}) && !governors.Initialize(f.a.object) &&
          governors.Initialize(f.p.object), "player registrations");
    f.data.alive.push_back(&f.dead);
    items(all, {f.minor.object, f.p.object});
    items(majors, {f.p.object});
    items(governors, {f.governor.object});
    Events a(all), m(majors), g(governors);
    for (auto* row : {&f.p, &f.minor}) {
        f.data.player_initialized.Emit(*row);
        f.data.player_destroyed.Emit(*row);
        f.data.revived.Emit(*row);
    }
    f.data.appointed.Emit(f.rival);
    f.data.appointed.Emit(f.governor);
    check(a.ids == std::vector<Id>{1,-1,1,2,-2,2} && m.ids == std::vector<Id>{1,-1,1} &&
          g.ids == std::vector<Id>{18}, "player and governor notifications");
}

void cities() {
    Fixture f;
    col::AllCities all{f.data};
    col::PlayerCities own{f.data};
    col::PlayerCapitalCity capital{f.data};
    col::OwnerCity cached{f.data};
    Objects out;
    check(!cached.GetItems(out) && !cached.Initialize(f.p.object) && cached.Initialize(f.a.object) &&
          all.Initialize({}) && !own.Initialize(f.a.object) && own.Initialize(f.p.object) &&
          capital.Initialize(f.p.object), "city initializers");
    f.live = nullptr;
    check(!cached.Initialize(f.a.object), "missing city");
    items(cached, {f.a.object});
    items(all, {f.foreign.object, f.a.object, f.b.object});
    items(own, {f.a.object, f.b.object});
    items(capital, {f.a.object});
    Events a(all), o(own), c(capital);
    for (auto* row : {&f.foreign, &f.ruins, &f.b}) {
        f.data.built.Emit(*row, true);
        f.data.city_destroyed.Emit(*row);
    }
    check(a.ids == std::vector<Id>{11,-11,12,-12,10,-10} &&
          o.ids == std::vector<Id>{-12,10,-10} && c.changes == 2, "city event filters");
    f.a.transferring = true;
    f.data.city_destroyed.Emit(f.a);
    f.data.capital_changed.Emit(f.foreign);
    f.data.capital_changed.Emit(f.b);
    check(c.changes == 3, "transfer skips destroy invalidation");
    capital.OnCityDestroyed(f.b);
    capital.OnPlayerCapitalCityChanged(f.a);
    check(c.changes == 5, "direct capital notifications");
    f.a.capital = false;
    f.b.capital = true;
    items(capital, {f.b.object});
}

void districts() {
    Fixture f;
    col::AllDistricts all{f.data};
    col::PlayerDistricts own{f.data};
    col::CityDistricts city{f.data};
    check(all.Initialize({}) && !own.Initialize({}) && own.Initialize(f.p.object) &&
          !city.Initialize(f.p.object) && city.Initialize(f.a.object), "district initializers");
    items(all, {f.other.object, f.two.object, f.one.object});
    items(own, {f.two.object, f.one.object});
    items(city, {f.one.object});
    f.live = nullptr;
    items(city, {});
    Events a(all), o(own), c(city);
    for (auto* row : {&f.other, &f.two, &f.pending, &f.marked, &f.one}) {
        f.data.constructed.Emit(*row, row != &f.one);
        f.data.district_destroyed.Emit(*row);
    }
    check(a.ids == std::vector<Id>{15,-15,14,-14,-16,-17,13,-13} &&
          o.ids == std::vector<Id>{14,-14,-16,-17,13,-13} &&
          c.ids == std::vector<Id>{-16,-17,13,-13}, "district owner, city and completion");
}

void units() {
    Fixture f;
    col::AllUnits all{f.data};
    col::PlayerUnits own{f.data};
    col::PlayerCityStateUnits states{f.data};
    check(all.Initialize({}) && !own.Initialize({}) && own.Initialize(f.p.object) &&
          !states.Initialize({}) && states.Initialize(f.p.object), "unit initializers");
    items(all, {f.first.object, f.last.object, f.unit.object});
    items(own, {f.unit.object});
    items(states, {f.first.object, f.last.object});
    Events a(all), o(own), s(states);
    for (auto* row : {&f.lost, &f.first, &f.unit}) {
        f.data.unit_created.Emit(*row, nullptr);
        f.data.unit_destroyed.Emit(*row);
    }
    check(a.ids == std::vector<Id>{5,-5,6,-6,4,-4} && o.ids == std::vector<Id>{5,-5,4,-4} &&
          s.ids == std::vector<Id>{6,-6}, "unit deltas");
    f.data.token.Emit(f.p, f.minor, 7, 1, false);
    f.minor.suzerain = -1;
    items(states, {});
    f.data.unit_created.Emit(f.first, nullptr);
    f.data.unit_destroyed.Emit(f.last);
    f.data.token.Emit(f.p, f.minor, 1, 2, false);
    f.data.token.Emit(f.p, f.minor, 2, 1, true);
    f.minor.suzerain = 1;
    f.data.token.Emit(f.p, f.minor, 1, -1, false);
    f.data.player_destroyed.Emit(f.p);
    f.data.revived.Emit(f.p);
    f.data.player_destroyed.Emit(f.minor);
    f.data.revived.Emit(f.minor);
    check(s.ids == std::vector<Id>{6,-6,-6,-7,6,7} && s.changes == 2, "city-state unit transfer");
}

void streams() {
    Fixture f;
    col::CityTrainedUnits city{f.data};
    col::PlayerTrainedUnits player{f.data};
    col::PlayerBuiltCities built{f.data};
    check(!city.Initialize({}) && city.Initialize(f.a.object) && !player.Initialize({}) &&
          player.Initialize(f.p.object) && built.Initialize(f.p.object), "stream initializers");
    for (SimpleCollection* c : std::array<SimpleCollection*,3>{&city, &player, &built}) {
        Objects out{f.p.object};
        check(c->IsStreamingCollection() && !c->GetItems(out) && out.size() == 1 &&
              !c->Items(out) && out.empty(), "no snapshot");
    }
    Events c(city), p(player), b(built);
    f.data.unit_created.Emit(f.unit, &f.a);
    f.data.unit_initialized.Emit(f.unit, nullptr);
    f.data.unit_initialized.Emit(f.unit, &f.foreign);
    f.data.unit_initialized.Emit(f.first, &f.a);
    f.data.unit_initialized.Emit(f.lost, &f.b);
    f.live = nullptr;
    f.data.unit_initialized.Emit(f.unit, &f.a);
    f.data.built.Emit(f.foreign, false);
    f.data.built.Emit(f.a, true);
    f.data.built.Emit(f.a, false);
    built.OnCityCreated(f.b, false);
    check(c.ids == std::vector<Id>{6} && p.ids == std::vector<Id>{6,5,4} &&
          b.ids == std::vector<Id>{9,10}, "training source and city creation");
}
} // namespace

int main() {
    try {
        factories();
        players();
        cities();
        districts();
        units();
        streams();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Collections::AllCities
// XP2 test 0x2560a10
void test_0x2560a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2560a10";
}
// XP2 test 0x2398b60
void test_0x2398b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2398b60";
}
// XP2 test 0x2398bd0
void test_0x2398bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2398bd0";
}
// XP2 test 0x2398c00
void test_0x2398c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2398c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllDistricts
// XP2 test 0x25612e0
void test_0x25612e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25612e0";
}
// XP2 test 0x2398ea0
void test_0x2398ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2398ea0";
}
// XP2 test 0x2398f10
void test_0x2398f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2398f10";
}
// XP2 test 0x2398f40
void test_0x2398f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2398f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllPlayers
// XP2 test 0x2459290
void test_0x2459290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2459290";
}
// XP2 test 0x233e730
void test_0x233e730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233e730";
}
// XP2 test 0x233e7d0
void test_0x233e7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233e7d0";
}
// XP2 test 0x233e800
void test_0x233e800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233e800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::AllUnits
// XP2 test 0x245b970
void test_0x245b970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x245b970";
}
// XP2 test 0x233f340
void test_0x233f340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233f340";
}
// XP2 test 0x233f3b0
void test_0x233f3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233f3b0";
}
// XP2 test 0x233f3e0
void test_0x233f3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::CityDistricts
// XP2 test 0x2566090
void test_0x2566090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2566090";
}
// XP2 test 0x239b280
void test_0x239b280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b280";
}
// XP2 test 0x239b2f0
void test_0x239b2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b2f0";
}
// XP2 test 0x239b320
void test_0x239b320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::CityTrainedUnits
// XP2 test 0x2566960
void test_0x2566960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2566960";
}
// XP2 test 0x239b6f0
void test_0x239b6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b6f0";
}
// XP2 test 0x239b750
void test_0x239b750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b750";
}
// XP2 test 0x239b780
void test_0x239b780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239b780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::MajorPlayers
// XP2 test 0x245f410
void test_0x245f410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x245f410";
}
// XP2 test 0x23404c0
void test_0x23404c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23404c0";
}
// XP2 test 0x2340560
void test_0x2340560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2340560";
}
// XP2 test 0x2340590
void test_0x2340590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2340590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerCity
// XP2 test 0x2430d20
void test_0x2430d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430d20";
}
// XP2 test 0x2430d50
void test_0x2430d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430d50";
}
// XP2 test 0x2460600
void test_0x2460600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2460600";
}
// XP2 test 0x2340c10
void test_0x2340c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2340c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerBuiltCities
// XP2 test 0x256b930
void test_0x256b930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256b930";
}
// XP2 test 0x239e4d0
void test_0x239e4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239e4d0";
}
// XP2 test 0x239e530
void test_0x239e530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239e530";
}
// XP2 test 0x239e560
void test_0x239e560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239e560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCapitalCity
// XP2 test 0x2461fb0
void test_0x2461fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2461fb0";
}
// XP2 test 0x2340f60
void test_0x2340f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2340f60";
}
// XP2 test 0x2340fd0
void test_0x2340fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2340fd0";
}
// XP2 test 0x2341000
void test_0x2341000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2341000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCities
// XP2 test 0x256ccb0
void test_0x256ccb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256ccb0";
}
// XP2 test 0x239eaf0
void test_0x239eaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239eaf0";
}
// XP2 test 0x239eb60
void test_0x239eb60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239eb60";
}
// XP2 test 0x239eb90
void test_0x239eb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239eb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCityStateUnits
// XP2 test 0x256d5a0
void test_0x256d5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256d5a0";
}
// XP2 test 0x239ee40
void test_0x239ee40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ee40";
}
// XP2 test 0x239ef30
void test_0x239ef30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ef30";
}
// XP2 test 0x239ef60
void test_0x239ef60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239ef60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerDistricts
// XP2 test 0x256dee0
void test_0x256dee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256dee0";
}
// XP2 test 0x239f430
void test_0x239f430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239f430";
}
// XP2 test 0x239f4a0
void test_0x239f4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239f4a0";
}
// XP2 test 0x239f4d0
void test_0x239f4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239f4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerGovernors
// XP2 test 0x256e7b0
void test_0x256e7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256e7b0";
}
// XP2 test 0x239f770
void test_0x239f770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239f770";
}
// XP2 test 0x239f7d0
void test_0x239f7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239f7d0";
}
// XP2 test 0x239f800
void test_0x239f800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239f800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerTrainedUnits
// XP2 test 0x256f270
void test_0x256f270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x256f270";
}
// XP2 test 0x239fa40
void test_0x239fa40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239fa40";
}
// XP2 test 0x239faa0
void test_0x239faa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239faa0";
}
// XP2 test 0x239fad0
void test_0x239fad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239fad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerUnits
// XP2 test 0x2464970
void test_0x2464970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2464970";
}
// XP2 test 0x2341fc0
void test_0x2341fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2341fc0";
}
// XP2 test 0x2342030
void test_0x2342030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2342030";
}
// XP2 test 0x2342060
void test_0x2342060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2342060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitNearestOwnerCity
// XP2 test 0x2571660
void test_0x2571660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2571660";
}
// XP2 test 0x23a0660
void test_0x23a0660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a0660";
}
// XP2 test 0x23a06d0
void test_0x23a06d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a06d0";
}
// XP2 test 0x23a0650
void test_0x23a0650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a0650";
}
#endif // XP2 scaffold
