#include "c6/game_effects_objects_congress.hpp"
#include "effect_owner_fixture.hpp"

int main() {
    OwnerFixture f;
    ev::CongressObject object(f.objects);
    check(object.EditGame() == &f.game && object.GetGame() == &f.game, "shared game");
    check(!object.IsTemporary() && object.GetTypeId().bytes.front() == 0xde &&
          object.Equal(ev::CongressObject(f.objects)) && !object.Equal(ev::TeamObject(f.objects, 0)),
          "one congress per game");
    check(object.QueryInterface(ev::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

#if 0 // XP2 scaffold
// GameEffects::Objects::Congress
// XP2 test 0x23e9a00
void test_0x23e9a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9a00";
}
// XP2 test 0x23e9b50
void test_0x23e9b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9b50";
}
// XP2 test 0x23e9a40
void test_0x23e9a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9a40";
}
// XP2 test 0x23e9a80
void test_0x23e9a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9a80";
}
// XP2 test 0x23e9ca0
void test_0x23e9ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e9ca0";
}
#endif // XP2 scaffold
