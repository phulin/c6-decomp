#include "ModifierObjectViews.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    GameEffects::Objects::Game object(f.objects, 3, -42);
    check(object.GetGameSubType() == 3 && object.GetGameSubValue() == -42, "signed game subtype payload");
    check(object.Equal(GameEffects::Objects::Game(f.objects, 3, -42)) &&
          !object.Equal(GameEffects::Objects::Game(f.objects, 4, -42)) && !object.Equal(GameEffects::Objects::Game(f.objects, 3, 42)),
          "game subtype and value distinguish owners");
    check(Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0xe2 && !object.Equal(GameEffects::Objects::Team(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IGameInterface*>(&object), "Game interface");
    auto primary = object.GetPrimaryObject();
    auto& base = dynamic_cast<GameEffects::Objects::Game&>(*primary);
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

// XP2 test 0x23eb6c0 Game::GetTypeName
// XP2 test 0x23eb700 Game::GetName
// XP2 test 0x23eb7d0 Game::ToString
// XP2 test 0x23eb810 Game::operator
