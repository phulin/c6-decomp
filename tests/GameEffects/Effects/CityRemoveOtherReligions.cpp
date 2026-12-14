#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameCore/City/Transfer.hpp"

#include "EffectOwnerFixture.hpp"

void CheckCityRemoveOtherReligions() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    Simulation::Modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::Effects::CityRemoveOtherReligions effect(bindings);
    def->arguments = {{"Amount", "50"}};
    check(effect.Initialize(def) && !effect.Apply(f.city), "missing player religion");
    Simulation::CityTransfer::World world{f.cities};
    Simulation::CityTransfer::Player player{world, 0};
    Simulation::CityTransfer::Roster roster{player};
    f.religions.religions.Edit().push_back({1, 0});
    auto& list = f.city.faith.entries;
    list = {{1, 1, 256}, {2, 3, 1024}, {-1, 0, 512}};
    check(effect.Apply(f.city) && list[0].pressure == 256 && list[1].pressure == 512 &&
          list[2].pressure == 512, "preserve founded and unaffiliated pressure");
    f.religions.religions.Edit()[0].type = 2;
    check(effect.Remove(f.city) && list[0].pressure == 384 && list[1].pressure == 512 &&
          list[2].pressure == 512, "remove resolves the current religion and uses negative amount");
}
