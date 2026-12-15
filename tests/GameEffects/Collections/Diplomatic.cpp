#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Modifiers;
namespace col = Simulation::Modifiers::Collections;
using col::AllianceReference;
using Store = Simulation::Congress::EmergencyStore;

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

struct AllianceSubject final : GameEffects::Objects::ModifierObject, Simulation::Modifiers::Events::AllianceInterface {
    AllianceSubject(Id instance, AllianceReference alliance) : GameEffects::Objects::ModifierObject{instance}, alliance{alliance} {}
    AllianceReference GetAlliance() const override { return alliance; }
    AllianceReference alliance;
};

struct EmergencySubject final : GameEffects::Objects::ModifierObject, Simulation::Modifiers::Events::EmergencyInterface {
    EmergencySubject(Id instance, Store::Key key) : GameEffects::Objects::ModifierObject{instance}, key{key} {}
    Store::Key GetEmergency() const override { return key; }
    Store::Key key;
};

struct Fixture {
    col::Roster data;
    Store store;
    GameCore::Game::DiplomaticRelations game{4};
    col::DiplomaticRoster groups{data, store, game};
    col::Player p{std::make_shared<PlayerSubject>(1, 1), 1}, q{object(2), 2}, other{object(3), 3};
    col::City a{object(4), {1, 10}, true}, b{object(5), {2, 10}, true};
    col::City ruins{object(6), {1, 11}, false, true}, outside{object(7), {3, 10}};
    col::District d{object(8), a.key}, e{object(9), b.key}, pending{object(10), a.key, false};
    col::District marked{object(11), b.key, true, true}, distant{object(12), outside.key};
    col::Unit u{object(13), 1}, v{object(14), 2}, lost{object(15), 1, true}, third{object(16), 3};
    std::shared_ptr<AllianceSubject> pair = std::make_shared<AllianceSubject>(17, AllianceReference{2, 1, 5});
    std::shared_ptr<EmergencySubject> emergency = std::make_shared<EmergencySubject>(18, Store::Key{2, 4, 10});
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

void lifetimes() {
    Fixture f;
    auto& r = f.data;
    {
        using namespace GameEffects::Collections;
        EmergencyCapitalCities capitals{f.groups};
        EmergencyCities cities{f.groups};
        EmergencyDistricts districts{f.groups};
        EmergencyPlayers players{f.groups};
        EmergencyUnits units{f.groups};
        PlayerAlliances alliances{f.groups};
        check(!capitals.GetOwner() && !cities.GetOwner() && !districts.GetOwner() &&
              !players.GetOwner() && !units.GetOwner() && !alliances.GetOwner() &&
              r.capital_changed.Empty() && r.built.Empty() && r.constructed.Empty() &&
              r.player_initialized.Empty() && r.unit_created.Empty() && f.groups.declared.Empty(),
              "no emergency or alliance owner or listeners at construction");
        check(capitals.Initialize(f.emergency) && cities.Initialize(f.emergency) &&
              districts.Initialize(f.emergency) && players.Initialize(f.emergency) &&
              units.Initialize(f.emergency) && alliances.Initialize(f.p.object), "bind diplomatic owners");
        check(!r.capital_changed.Empty() && !r.built.Empty() && !r.city_destroyed.Empty() &&
              !r.constructed.Empty() && !r.district_destroyed.Empty() && !r.player_destroyed.Empty() &&
              !r.player_initialized.Empty() && !r.unit_created.Empty() && !r.unit_destroyed.Empty() &&
              !f.groups.declared.Empty() && !f.groups.ended.Empty(), "diplomatic handles active");
    }
    check(r.capital_changed.Empty() && r.built.Empty() && r.city_destroyed.Empty() &&
          r.constructed.Empty() && r.district_destroyed.Empty() && r.player_destroyed.Empty() &&
          r.player_initialized.Empty() && r.unit_created.Empty() && r.unit_destroyed.Empty() &&
          f.groups.declared.Empty() && f.groups.ended.Empty(), "release all diplomatic handles");
    {
        GameEffects::Collections::AllianceCities cities{f.groups};
        GameEffects::Collections::AllianceDistricts districts{f.groups};
        GameEffects::Collections::AlliancePlayers players{f.groups};
        GameEffects::Collections::AllianceUnits units{f.groups};
        check(cities.Initialize(f.pair) && districts.Initialize(f.pair) &&
              players.Initialize(f.pair) && units.Initialize(f.pair), "bind alliance");
        check(!r.built.Empty() && !r.city_destroyed.Empty() && !r.constructed.Empty() &&
              !r.district_destroyed.Empty() && !r.player_destroyed.Empty() &&
              !r.player_initialized.Empty() && r.revived.Empty() && !r.unit_created.Empty() &&
              !r.unit_destroyed.Empty(), "alliance event sources");
    }
    check(r.built.Empty() && r.city_destroyed.Empty() && r.constructed.Empty() &&
          r.district_destroyed.Empty() && r.player_destroyed.Empty() &&
          r.player_initialized.Empty() && r.unit_created.Empty() && r.unit_destroyed.Empty(),
          "alliance subscriptions released");

    auto trained = f.groups.Factory(1, GameEffects::Collections::AllianceTrainedUnits::GetTypeName())->create({});
    check(trained && !r.unit_created.Empty(), "training subscribes without an alliance interface");
    Events events(*trained);
    r.unit_created.Emit({object(22), -1}, nullptr);
    r.unit_created.Emit({object(23), 0}, nullptr);
    check(events.ids == std::vector<Id>{23}, "training starts with zeroed player IDs");
    trained.reset();
    check(r.unit_created.Empty(), "release training subscription");
}

void factories() {
    Fixture f;
    f.factory<GameEffects::Collections::AllianceCities>("COLLECTION_ALLIANCE_CITIES", f.pair);
    f.factory<GameEffects::Collections::AllianceDistricts>("COLLECTION_ALLIANCE_DISTRICTS", f.pair);
    f.factory<GameEffects::Collections::AlliancePlayers>("COLLECTION_ALLIANCE_PLAYERS", f.pair);
    f.factory<GameEffects::Collections::AllianceTrainedUnits>("COLLECTION_ALLIANCE_TRAINED_UNITS", f.pair);
    f.factory<GameEffects::Collections::AllianceUnits>("COLLECTION_ALLIANCE_UNITS", f.pair);
    f.factory<GameEffects::Collections::EmergencyCapitalCities>("COLLECTION_EMERGENCY_CAPITAL_CITIES", f.emergency);
    f.factory<GameEffects::Collections::EmergencyCities>("COLLECTION_EMERGENCY_CITIES", f.emergency);
    f.factory<GameEffects::Collections::EmergencyDistricts>("COLLECTION_EMERGENCY_DISTRICTS", f.emergency);
    f.factory<GameEffects::Collections::EmergencyPlayers>("COLLECTION_EMERGENCY_PLAYERS", f.emergency);
    f.factory<GameEffects::Collections::EmergencyUnits>("COLLECTION_EMERGENCY_UNITS", f.emergency);
    f.factory<GameEffects::Collections::PlayerAlliances>("COLLECTION_PLAYER_ALLIANCES", f.p.object);
    check(!f.groups.Factory(1, "MISSING"), "unregistered collection");
    f.data.unit_created.Emit(f.u, nullptr);
    f.data.city_destroyed.Emit(f.a);
}

void alliances() {
    Fixture f;
    GameEffects::Collections::AllianceCities cities{f.groups};
    GameEffects::Collections::AllianceDistricts districts{f.groups};
    GameEffects::Collections::AlliancePlayers players{f.groups};
    GameEffects::Collections::AllianceUnits units{f.groups};
    GameEffects::Collections::AllianceTrainedUnits trained{f.groups};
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
    f.pair->alliance.first = 8;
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
    GameEffects::Collections::EmergencyCapitalCities capitals{f.groups};
    GameEffects::Collections::EmergencyCities cities{f.groups};
    GameEffects::Collections::EmergencyDistricts districts{f.groups};
    GameEffects::Collections::EmergencyPlayers players{f.groups};
    GameEffects::Collections::EmergencyUnits units{f.groups};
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
    f.emergency->key = {2, 4, 11};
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
    GameEffects::Collections::PlayerAlliances alliances{f.groups};
    Objects out;
    check(!alliances.Initialize(f.pair) && !alliances.GetItems(out) &&
          alliances.Initialize(f.p.object), "player interface required");
    check(col::MakeAllianceReference(f.q, f.p, 5) == f.pair->alliance, "preserve participant order");
    GameCore::Player::Diplomacy first, second;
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
    lifetimes();
    factories();
    alliances();
    emergencies();
    player_alliances();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
