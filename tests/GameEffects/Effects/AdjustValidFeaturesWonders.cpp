#include "GameCore/Unit/Activation.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"

#include "EffectOwnerFixture.hpp"

void CheckAdjustValidFeaturesWonders() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    Simulation::Modifiers::WorldBindings bindings{f.b, climate};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::Effects::AdjustValidFeaturesWonders effect(bindings);
    f.defs.features[0].name = "FEATURE_FOREST";
    f.defs.features[0].collection_index = 2;
    def->arguments = {{"FeatureType", "FEATURE_FOREST"}};
    auto& queue = f.city.queue;
    queue.valid_wonder_features.resize(3);
    check(effect.Initialize(def) && effect.Apply(f.city) && effect.Apply(f.city) &&
          queue.GetValidFeatureForWonder(2) && !queue.GetValidFeatureForWonder(0), "feature index");
    check(effect.Remove(f.city) && !queue.GetValidFeatureForWonder(2), "flag does not stack");
}
