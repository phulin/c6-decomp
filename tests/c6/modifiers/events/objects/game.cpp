#include "c6/modifiers/events/objects/game.hpp"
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
