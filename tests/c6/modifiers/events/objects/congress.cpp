#include "c6/modifiers/events/objects/congress.hpp"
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

// XP2 test 0x23e9a00 Congress::~Congress
// XP2 test 0x23e9a40 Congress::GetTypeName
// XP2 test 0x23e9a80 Congress::GetName
// XP2 test 0x23e9b50 Congress::ToString
// XP2 test 0x23e9ca0 Congress::operator
