#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "c6/city_transfer/city_transfer.hpp"

#include "effect_owner_fixture.hpp"

void CheckCityRemoveOtherReligions() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    climate::Manager climate{fuel, &f.yields};
    modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<modifiers::SimpleModifierDefinition>();
    GameEffects::Effects::CityRemoveOtherReligions effect(bindings);
    def->arguments = {{"Amount", "50"}};
    check(effect.Initialize(def) && !effect.Apply(f.city), "missing player religion");
    city_transfer::World world{f.cities};
    city_transfer::Player player{world, 0};
    city_transfer::Roster roster{player};
    f.religions.religions.Edit().push_back({1, 0});
    auto& list = f.city.faith.entries;
    list = {{1, 1, 256}, {2, 3, 1024}, {-1, 0, 512}};
    check(effect.Apply(f.city) && list[0].pressure == 256 && list[1].pressure == 512 &&
          list[2].pressure == 512, "preserve founded and unaffiliated pressure");
    f.religions.religions.Edit()[0].type = 2;
    check(effect.Remove(f.city) && list[0].pressure == 384 && list[1].pressure == 512 &&
          list[2].pressure == 512, "remove resolves the current religion and uses negative amount");
}
