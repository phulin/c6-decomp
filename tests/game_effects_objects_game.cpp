#include "c6/game_effects_objects_game.hpp"
#include "effect_owner_fixture.hpp"

int main() {
    OwnerFixture f;
    ev::GameObject object(f.objects, 3, -42);
    check(object.GetGameSubType() == 3 && object.GetGameSubValue() == -42, "signed game subtype payload");
    check(object.Equal(ev::GameObject(f.objects, 3, -42)) &&
          !object.Equal(ev::GameObject(f.objects, 4, -42)) && !object.Equal(ev::GameObject(f.objects, 3, 42)),
          "game subtype and value distinguish owners");
    check(object.GetGame() == &f.game && object.EditGame() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0xe2 && !object.Equal(ev::TeamObject(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(ev::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    auto primary = object.GetPrimaryObject();
    auto& base = dynamic_cast<ev::GameObject&>(*primary);
    check(!base.GetGameSubType() && !base.GetGameSubValue() && base.GetPrimaryObject() == primary,
          "primary owner uses zero subtype and value");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

#if 0 // XP2 scaffold
// GameEffects::Objects::Game
// XP2 test 0x23eb660
void test_0x23eb660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eb660";
}
// XP2 test 0x23eb7d0
void test_0x23eb7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eb7d0";
}
// XP2 test 0x23eb6c0
void test_0x23eb6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eb6c0";
}
// XP2 test 0x23eb700
void test_0x23eb700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eb700";
}
// XP2 test 0x23eb810
void test_0x23eb810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23eb810";
}
#endif // XP2 scaffold
