#include "ModifierObjectViews.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    GameCore::Map::Instance world(f.map, f.b);
    Congress::EmergencyStore store;
    using Key = Congress::EmergencyStore::Key;
    const Key key{0, 8, 13};
    GameEffects::Objects::Emergency object(f.objects, store, {world}, key);
    check(object.GetEmergency() == GameEffects::EmergencyReference{GameCore::PlayerTypes(0), GameCore::EmergencyTypes(8), 13} && object.Equal(GameEffects::Objects::Emergency(f.objects, store, {world}, key)) &&
          !object.Equal(GameEffects::Objects::Emergency(f.objects, store, {world}, {0, 8, 14})), "exact emergency key");
    f.game.player_to_index[0] = 0;
    check(int(object.GetPlayerId()) == 0 && object.EditPlayer() == &f.game.players[0] &&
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
    check(Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0x1b && !object.Equal(GameEffects::Objects::Team(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(GameEffects::IEmergencyInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IEmergencyInterface*>(&object), "Emergency interface");
    check(object.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<GameEffects::IGameInterface*>(&object), "Game interface");
    check(object.QueryInterface(GameEffects::IPlayerInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::PlayerInterface*>(&object), "Player interface");
    check(object.QueryInterface(GameEffects::ICityInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::CityInterface*>(&object), "City interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

// XP2 test 0x23eaca0 Emergency::GetTypeName
// XP2 test 0x23eace0 Emergency::GetName
// XP2 test 0x23eafa0 Emergency::ToString
// XP2 test 0x23eb120 Emergency::operator
