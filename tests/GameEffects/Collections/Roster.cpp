#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/ExternalTypes.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Modifiers;
namespace col = Simulation::Modifiers::Collections;
using Simulation::WorkerCityID;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<GameEffects::Objects::ModifierObject>(id); }

struct PlayerSubject final : GameEffects::Objects::ModifierObject, Simulation::Modifiers::Events::PlayerInterface {
    PlayerSubject(Id instance, Id player) : GameEffects::Objects::ModifierObject{instance}, player{player} {}
    Simulation::Modifiers::Events::Player* EditPlayer() override { return nullptr; }
    const Simulation::Modifiers::Events::Player* GetPlayer() const override { return nullptr; }
    GameCore::PlayerTypes GetPlayerId() const override { return GameCore::PlayerTypes(player); }
    Id player;
};

struct CitySubject final : GameEffects::Objects::ModifierObject, Simulation::Modifiers::Events::CityInterface {
    CitySubject(Id instance, Simulation::Modifiers::Events::Component component)
        : GameEffects::Objects::ModifierObject{instance}, component{component} {}
    Simulation::Modifiers::Events::Component GetCityComponentId() const override { return component; }
    Simulation::Modifiers::Events::City* EditCity() override { return nullptr; }
    Simulation::Modifiers::Events::City* GetCity() const override { return nullptr; }
    Simulation::Modifiers::Events::Component component;
};

Object player_object(Id instance, Id player) { return std::make_shared<PlayerSubject>(instance, player); }
Object city_object(Id instance, Simulation::Modifiers::Events::Component component) {
    return std::make_shared<CitySubject>(instance, component);
}

struct Fixture {
    col::Roster data;
    col::Player p{player_object(1, 1), 1}, minor{player_object(2, 2), 2, false, true, true, 1};
    col::Player dead{object(3), 3, true, false, false};
    col::Unit unit{object(4), 1}, lost{object(5), 1, true};
    col::Unit first{object(6), 2}, last{object(7), 2}, dying{object(8), 2, true};
    col::City a{city_object(9, {GameCore::PlayerTypes(1), 4, GameCore::Player::ComponentID::CITY}), {1, 4}, true}, b{object(10), {1, 5}};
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
        data.player = [this](Id id) { return id == 1 ? &p : id == 2 ? &minor : nullptr; };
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
    explicit Events(GameEffects::Collections::SimpleCollection& c) {
        c.GetOnChanged().Subscribe([this] { ++changes; });
        c.GetOnItemsAddedOrRemoved().Subscribe([this](const Object& o, bool add) {
            ids.push_back((add ? 1 : -1) * o->GetInstanceId());
        });
    }
};

void items(GameEffects::Collections::SimpleCollection& c, const Objects& expected) {
    Objects out{object(-1)};
    check(c.Items(out) && out == expected, "ordered collection snapshot");
}

struct TeamSubject final : GameEffects::Objects::ModifierObject, GameEffects::ITeamInterface {
    GameCore::TeamTypes GetTeam() const override { return GameCore::TeamTypes(4); }
    GameEffects::IModifierObjectInterface* QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId& id, bool) override {
        return id == GameEffects::ITeamInterface::GetInterfaceTypeId() ? this : nullptr;
    }
    const GameCore::Player::List* GetTeamPlayers() const override { return nullptr; }
};

void team_queries() {
    struct Delegate final : GameEffects::Objects::ModifierObject {
        TeamSubject team;
        bool available = true;
        std::vector<long> references;
        GameEffects::IModifierObjectInterface* QueryInterface(
            const GameEffects::ModifierObjectInterfaceTypeId& id, bool report) override {
            check(report && id == GameEffects::ITeamInterface::GetInterfaceTypeId(), "team GUID and report flag");
            references.push_back(weak_from_this().use_count());
            return available ? &team : nullptr;
        }
    };
    auto owner = std::make_shared<Delegate>();
    col::Roster roster;
    col::Player member{object(1), 1}, rival{object(2), 2};
    member.team = 4;
    rival.team = 3;
    roster.majors = roster.alive = {&rival, &member};
    GameEffects::Collections::TeamPlayers players(roster);
    GameEffects::Collections::MajorOpposingPlayers opponents(roster);
    check(players.Initialize(owner) && owner->references.empty(), "snapshot defers query");
    items(players, {member.object});
    check(opponents.Initialize(owner), "opponents cache delegated team");
    owner->available = false;
    items(players, {});
    items(opponents, {rival.object});
    check(owner->references == std::vector<long>{2, 4, 3},
          "snapshot borrows owner, opponent initialization keeps a local shared reference");
}

template<class T>
void lifecycle(col::Roster& roster, const Object& owner, auto&... signals) {
    std::unique_ptr<GameEffects::Collections::SimpleCollection> collection = std::make_unique<T>(roster);
    check(!collection->GetOwner() && (signals.Empty() && ...), "unbound roster collection");
    check(collection->Initialize(owner) && collection->GetOwner() == owner &&
          (!signals.Empty() && ...), "bind roster handles");
    check(collection->OnInitialize(), "refresh roster subscriptions");
    collection.reset();
    check((signals.Empty() && ...), "virtual deletion releases current and previous subscriptions");
}

void lifetimes() {
    Fixture f;
    auto& r = f.data;
    using namespace GameEffects::Collections;
    const auto team = std::make_shared<TeamSubject>();
    f.p.team = 0;
    {
        MajorOpposingPlayers opponents{r};
        items(opponents, {});
        check(!opponents.Initialize(f.p.object) && r.revived.Empty(), "reject owner without a team");
    }
    lifecycle<MajorPlayers>(r, team, r.player_destroyed, r.player_initialized, r.revived);
    lifecycle<MajorTeams>(r, team, r.player_destroyed, r.player_initialized, r.revived);
    lifecycle<MajorOpposingPlayers>(r, team, r.player_destroyed, r.player_initialized, r.revived);
    lifecycle<TeamPlayers>(r, team, r.player_destroyed, r.player_initialized, r.revived);
    lifecycle<CityTrainedUnits>(r, f.a.object, r.unit_initialized);
    lifecycle<PlayerTrainedUnits>(r, f.p.object, r.unit_initialized);
    lifecycle<PlayerBuiltCities>(r, f.p.object, r.built);
    lifecycle<PlayerGovernors>(r, f.p.object, r.appointed);
    lifecycle<CityDistricts>(r, f.a.object, r.constructed, r.district_destroyed);
    lifecycle<PlayerDistricts>(r, f.p.object, r.constructed, r.district_destroyed);
    lifecycle<PlayerUnits>(r, f.p.object, r.unit_created, r.unit_destroyed);
    lifecycle<PlayerCities>(r, f.p.object, r.built, r.city_destroyed);
    lifecycle<PlayerCapitalCity>(r, f.p.object, r.capital_changed, r.city_destroyed);
    lifecycle<UnitNearestOwnerCity>(r, f.p.object, r.built, r.city_destroyed);
    lifecycle<PlayerCityStateUnits>(r, f.p.object, r.unit_created, r.unit_destroyed,
                                    r.token, r.player_destroyed, r.revived);
    {
        GameEffects::Collections::AllCities cities{r};
        GameEffects::Collections::AllDistricts districts{r};
        GameEffects::Collections::AllPlayers players{r};
        GameEffects::Collections::AllUnits units{r};
        check(!cities.GetOwner() && !districts.GetOwner() && !players.GetOwner() && !units.GetOwner() &&
              r.built.Empty() && r.constructed.Empty() && r.unit_created.Empty() &&
              r.player_initialized.Empty(), "construction does not subscribe");
        check(cities.Initialize(f.p.object) && districts.Initialize(f.p.object) &&
              players.Initialize(f.p.object) && units.Initialize(f.p.object), "bind roster");
        check(!r.built.Empty() && !r.city_destroyed.Empty() && !r.constructed.Empty() &&
              !r.district_destroyed.Empty() && !r.player_destroyed.Empty() &&
              !r.player_initialized.Empty() && !r.revived.Empty() && !r.unit_created.Empty() &&
              !r.unit_destroyed.Empty(), "all roster connections live");
        Events events(cities);
        std::unique_ptr<GameEffects::Collections::SimpleCollection> other = std::make_unique<GameEffects::Collections::AllCities>(r);
        check(other->Initialize(f.p.object), "second city observer");
        other.reset();
        r.built.Emit(f.a, false);
        check(events.ids == std::vector<Id>{9}, "independent subscriptions survive virtual deletion");
    }
    check(r.built.Empty() && r.city_destroyed.Empty() && r.constructed.Empty() &&
          r.district_destroyed.Empty() && r.player_destroyed.Empty() &&
          r.player_initialized.Empty() && r.revived.Empty() && r.unit_created.Empty() &&
          r.unit_destroyed.Empty(), "roster destruction detaches all subscriptions");
}

void factories() {
    Fixture f;
    const auto& p = f.p.object;
    const auto& a = f.a.object;
    f.factory<GameEffects::Collections::AllPlayers>("COLLECTION_ALL_PLAYERS", p);
    f.factory<GameEffects::Collections::AllUnits>("COLLECTION_ALL_UNITS", p);
    f.factory<GameEffects::Collections::AllCities>("COLLECTION_ALL_CITIES", p);
    f.factory<GameEffects::Collections::AllDistricts>("COLLECTION_ALL_DISTRICTS", p);
    f.factory<GameEffects::Collections::MajorPlayers>("COLLECTION_MAJOR_PLAYERS", p);
    f.factory<GameEffects::Collections::PlayerUnits>("COLLECTION_PLAYER_UNITS", p);
    f.factory<GameEffects::Collections::PlayerCities>("COLLECTION_PLAYER_CITIES", p);
    f.factory<GameEffects::Collections::PlayerDistricts>("COLLECTION_PLAYER_DISTRICTS", p);
    f.factory<GameEffects::Collections::PlayerGovernors>("COLLECTION_PLAYER_GOVERNORS", p);
    f.factory<GameEffects::Collections::PlayerCapitalCity>("COLLECTION_PLAYER_CAPITAL_CITY", p);
    f.factory<GameEffects::Collections::PlayerCityStateUnits>("COLLECTION_PLAYER_CITY_STATE_UNITS", p);
    f.factory<GameEffects::Collections::OwnerCity>("COLLECTION_OWNER_CITY", a);
    f.factory<GameEffects::Collections::CityDistricts>("COLLECTION_CITY_DISTRICTS", a);
    f.factory<GameEffects::Collections::CityTrainedUnits>("COLLECTION_CITY_TRAINED_UNITS", a);
    f.factory<GameEffects::Collections::PlayerTrainedUnits>("COLLECTION_PLAYER_TRAINED_UNITS", p);
    f.factory<GameEffects::Collections::PlayerBuiltCities>("COLLECTION_PLAYER_BUILT_CITIES", p);
    check(!f.data.Factory(1, "MISSING"), "unknown name");
    check(!f.data.Factory(1, "COLLECTION_CITY_DISTRICTS")->create(p), "no city interface");
    f.data.built.Emit(f.a, false);
    f.data.player_initialized.Emit(f.p);
}

void players() {
    Fixture f;
    GameEffects::Collections::AllPlayers all{f.data};
    GameEffects::Collections::MajorPlayers majors{f.data};
    GameEffects::Collections::PlayerGovernors governors{f.data};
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
    GameEffects::Collections::AllCities all{f.data};
    GameEffects::Collections::PlayerCities own{f.data};
    GameEffects::Collections::PlayerCapitalCity capital{f.data};
    auto subject = city_object(30, {GameCore::PlayerTypes(1), 4, GameCore::Player::ComponentID::CITY});
    const auto references = f.a.object.use_count();
    {
        std::unique_ptr<GameEffects::Collections::SimpleCollection> held =
            std::make_unique<GameEffects::Collections::OwnerCity>(f.data);
        check(held->Initialize(subject) && f.a.object.use_count() == references + 1, "owner cache retains resolved city");
    }
    check(f.a.object.use_count() == references, "deleting through the base releases cached city");
    GameEffects::Collections::OwnerCity cached{f.data};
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
    GameEffects::Collections::AllDistricts all{f.data};
    GameEffects::Collections::PlayerDistricts own{f.data};
    GameEffects::Collections::CityDistricts city{f.data};
    check(all.Initialize({}) && !own.Initialize({}) && own.Initialize(f.p.object) &&
          !city.Initialize(f.p.object) && city.Initialize(f.a.object), "district initializers");
    items(all, {f.other.object, f.two.object, f.one.object});
    items(own, {f.two.object, f.one.object});
    items(city, {f.one.object});
    f.live = nullptr;
    items(city, {});
    auto captured = std::dynamic_pointer_cast<CitySubject>(f.a.object);
    captured->component.SetID(5);
    GameEffects::Collections::CityDistricts mismatched{f.data};
    auto other_type = city_object(31, {GameCore::PlayerTypes(1), 4, GameCore::Player::ComponentID::DISTRICT});
    check(mismatched.Initialize(other_type), "valid component captured");
    Events rejected(mismatched);
    Events a(all), o(own), c(city);
    for (auto* row : {&f.other, &f.two, &f.pending, &f.marked, &f.one}) {
        f.data.constructed.Emit(*row, row != &f.one);
        f.data.district_destroyed.Emit(*row);
    }
    check(rejected.ids.empty(), "district events compare component type as well as owner and id");
    check(a.ids == std::vector<Id>{15,-15,14,-14,-16,-17,13,-13} &&
          o.ids == std::vector<Id>{14,-14,-16,-17,13,-13} &&
          c.ids == std::vector<Id>{-16,-17,13,-13}, "district owner, city and completion");
}

void units() {
    Fixture f;
    GameEffects::Collections::AllUnits all{f.data};
    GameEffects::Collections::PlayerUnits own{f.data};
    GameEffects::Collections::PlayerCityStateUnits states{f.data};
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
    GameEffects::Collections::CityTrainedUnits city{f.data};
    GameEffects::Collections::PlayerTrainedUnits player{f.data};
    GameEffects::Collections::PlayerBuiltCities built{f.data};
    check(!city.Initialize({}) && city.Initialize(f.a.object) && !player.Initialize({}) &&
          player.Initialize(f.p.object) && built.Initialize(f.p.object), "stream initializers");
    for (GameEffects::Collections::SimpleCollection* c : std::array<GameEffects::Collections::SimpleCollection*,3>{&city, &player, &built}) {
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
        team_queries();
        lifetimes();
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
