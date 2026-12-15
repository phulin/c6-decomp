#include "GameCore/Game/Economic/Manager.hpp"
#include "GameEffects/Effects/Economic.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"

#include <memory>
#include <stdexcept>

int main() {
    GameCore::Game::Economic::Manager manager;
    GameEffects::Effects::CityGrantRandomResourceProduct effect{manager};
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::ArgumentProcessor arguments(definition, {});
    if (effect.GetTypeName() != "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT" ||
        !effect.Initialize(definition) || effect.resource != -1 ||
        effect.GetDefinitionIndex(arguments, "missing", -7) != -7 ||
        effect.Apply(Simulation::Modifiers::Object{}) || effect.SupportsRemove() ||
        effect.Remove(Simulation::Modifiers::Object{}))
        throw std::runtime_error("one-shot resource product effect defaults");
}

// XP2 test 0x24d2510 CityGrantRandomResourceProduct::CityGrantRandomResourceProduct
