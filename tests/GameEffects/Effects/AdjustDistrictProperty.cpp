#include "GameEffects/Effects/AdjustDistrictProperty.hpp"

#include "EffectOwnerFixture.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"

void CheckAdjustDistrictProperty() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    using Product = GameEffects::Effects::AdjustDistrictProperty;
    static_assert(sizeof(Product) == 16);
    GameEffects::Factories::EffectFactory<Product> factory;
    def->arguments = {{"Amount", "1"}, {"Key", "counter"}};
    auto& value = f.district.EditDynamicProperties()[GameCore::Utilities::MakeHash("counter")];
    value.Set(INT32_MAX);
    const auto subject = f.objects.MakeObject(f.district.native);
    const auto effect = factory.Create({game, std::make_shared<Simulation::Modifiers::DefinitionRef>(def), subject});
    check(effect && effect->Apply(subject, 7) && value.AsInt() == INT32_MIN,
          "district property wraps at int32 maximum");
    const auto& properties = f.placement.instance.GetDynamicProperties();
    check(&properties == &f.district.GetDynamicProperties() &&
          std::ranges::any_of(f.placement.instance.GetAutoArchive().variables, [&](const auto& field) {
              return field.value == &properties && field.dirty;
          }), "district stream and effects share the archived properties");
    value.Set(9);
    check(effect->Remove(subject, 7) && value.AsInt() == 8, "remove from live value");
    check(!effect->Apply(f.objects.MakeObject(&f.city), 7), "city is not a district");
}
