#include "c6/game_effects_objects_emergency.hpp"
#include "effect_owner_fixture.hpp"

int main() {
    OwnerFixture f;
    map::Instance world(f.map, f.b);
    congress::EmergencyStore store;
    using Key = congress::EmergencyStore::Key;
    const Key key{0, 8, 13};
    ev::EmergencyObject object(f.objects, store, {world}, key);
    check(object.GetEmergency() == key && object.Equal(ev::EmergencyObject(f.objects, store, {world}, key)) &&
          !object.Equal(ev::EmergencyObject(f.objects, store, {world}, {0, 8, 14})), "exact emergency key");
    f.game.player_to_index[0] = 0;
    check(object.GetPlayerId() == 0 && object.EditPlayer() == &f.game.players[0] &&
          object.GetPlayer() == &f.game.players[0], "target player");
    f.game.player_to_index[0] = -1;
    check(!object.EditPlayer() && !object.GetPlayer(), "unmapped target");
    f.game.player_to_index[0] = 0;
    auto missing = [&] {
        check(!object.EditCity() && !object.GetCity() && object.GetCityComponentId() == ev::Component{},
              "no emergency city");
    };
    missing();
    auto& event = store[{0, 8}];
    event.start = 13;
    event.data_type = 0;
    missing();
    py::Player mapped;
    f.yields.players.slots[0] = {0, &mapped};
    py::DistrictState center{0};
    f.tile.district = &center;
    f.tile.city_id = f.key.id;
    event.data = {static_cast<unsigned>(f.p.index), UINT32_MAX};
    event.data_type = 1;
    missing();
    event.data_type = 0;
    check(object.EditCity() == &f.city && object.GetCity() == &f.city &&
          object.GetCityComponentId() == f.city.GetComponentID(), "first plot resolves live city");
    std::swap(event.data.front(), event.data.back());
    missing();
    check(object.GetGame() == &f.game && object.EditGame() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0x1b && !object.Equal(ev::TeamObject(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(ev::IEmergencyInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::EmergencyInterface*>(&object), "Emergency interface");
    check(object.QueryInterface(ev::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    check(object.QueryInterface(ev::IPlayerInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::PlayerInterface*>(&object), "Player interface");
    check(object.QueryInterface(ev::ICityInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::CityInterface*>(&object), "City interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

#if 0 // XP2 scaffold
// GameEffects::Objects::Emergency
// XP2 test 0x23eac60
void test_0x23eac60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eac60";
}
// XP2 test 0x23eafa0
void test_0x23eafa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eafa0";
}
// XP2 test 0x23eaca0
void test_0x23eaca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eaca0";
}
// XP2 test 0x23eace0
void test_0x23eace0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eace0";
}
// XP2 test 0x23eb120
void test_0x23eb120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eb120";
}
#endif // XP2 scaffold
