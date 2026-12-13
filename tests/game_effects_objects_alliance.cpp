#include "c6/game_effects_objects_alliance.hpp"
#include "effect_owner_fixture.hpp"

int main() {
    OwnerFixture f;
    using modifiers::collections::AllianceReference;
    ev::AllianceObject object(f.objects, {5, -1, 9});
    check(object.GetAlliance() == AllianceReference{-1, 5, 9} &&
          object.Equal(ev::AllianceObject(f.objects, {-1, 5, 9})) &&
          !object.Equal(ev::AllianceObject(f.objects, {5, -1, 8})) &&
          !object.Equal(ev::AllianceObject(f.objects, {5, 0, 9})), "signed pair ordering and alliance type");
    check(ev::AllianceObject(f.objects, {5, 5, 2}).GetAlliance() == AllianceReference{5, 5, 2}, "tied IDs");
    check(object.GetGame() == &f.game && object.EditGame() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0xab && !object.Equal(ev::TeamObject(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(ev::IAllianceInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::AllianceInterface*>(&object), "Alliance interface");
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
// GameEffects::Objects::Alliance
// XP2 test 0x23e7f00
void test_0x23e7f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7f00";
}
// XP2 test 0x23e81a0
void test_0x23e81a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e81a0";
}
// XP2 test 0x23e7f40
void test_0x23e7f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7f40";
}
// XP2 test 0x23e7f80
void test_0x23e7f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7f80";
}
// XP2 test 0x23e8320
void test_0x23e8320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e8320";
}
#endif // XP2 scaffold
