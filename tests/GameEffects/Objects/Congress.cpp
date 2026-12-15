#include "ModifierObjectViews.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    GameEffects::Objects::Congress object(f.objects);
    check(Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game, "shared game");
    check(!object.IsTemporary() && object.GetTypeId().bytes.front() == 0xde &&
          object.Equal(GameEffects::Objects::Congress(f.objects)) && !object.Equal(GameEffects::Objects::Team(f.objects, 0)),
          "one congress per game");
    check(object.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IGameInterface*>(&object), "Game interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

// XP2 test 0x23e9a40 Congress::GetTypeName
// XP2 test 0x23e9a80 Congress::GetName
// XP2 test 0x23e9b50 Congress::ToString
// XP2 test 0x23e9ca0 Congress::operator
