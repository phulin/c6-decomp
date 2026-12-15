#include "ModifierObjectViews.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    GameEffects::Objects::Alliance object(f.objects, {5, -1, 9});
    check(object.GetAlliance() == GameEffects::AllianceReference{GameCore::PlayerTypes(-1), GameCore::PlayerTypes(5), GameCore::AllianceTypes(9)} &&
          object.Equal(GameEffects::Objects::Alliance(f.objects, {-1, 5, 9})) &&
          !object.Equal(GameEffects::Objects::Alliance(f.objects, {5, -1, 8})) &&
          !object.Equal(GameEffects::Objects::Alliance(f.objects, {5, 0, 9})), "signed pair ordering and alliance type");
    check(GameEffects::Objects::Alliance(f.objects, {5, 5, 2}).GetAlliance() == GameEffects::AllianceReference{GameCore::PlayerTypes(5), GameCore::PlayerTypes(5), GameCore::AllianceTypes(2)}, "tied IDs");
    check(Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0xab && !object.Equal(GameEffects::Objects::Team(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(GameEffects::IAllianceInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IAllianceInterface*>(&object), "Alliance interface");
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

// XP2 test 0x23e7f40 Alliance::GetTypeName
// XP2 test 0x23e7f80 Alliance::GetName
// XP2 test 0x23e81a0 Alliance::ToString
// XP2 test 0x23e8320 Alliance::operator
