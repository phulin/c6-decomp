#include "GameEffects/Effects/AdjustDistrictProperty.hpp"

#include "EffectOwnerFixture.hpp"

void CheckAdjustDistrictProperty() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    Simulation::Modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::Effects::AdjustDistrictProperty effect(bindings);
    def->arguments = {{"Amount", "1"}, {"Key", "counter"}};
    auto& value = f.district.EditDynamicProperties()[GameCore::Utilities::MakeHash("counter")];
    value.Set(INT32_MAX);
    const auto subject = f.objects.MakeObject(&f.district);
    check(effect.Initialize(def) && effect.Apply(subject) && value.AsInt() == INT32_MIN,
          "district property wraps at int32 maximum");
    value.Set(9);
    check(effect.Remove(subject) && value.AsInt() == 8, "remove from live value");
    check(!effect.Apply(f.objects.MakeObject(&f.city)), "city is not a district");
}
