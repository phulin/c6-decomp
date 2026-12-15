#include "Simulation/Economic.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameEffects/Effects/Economic.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameEffects/EffectParameters.hpp"

#include <memory>
#include <stdexcept>

int main() {
    GameCore::Game::Economic::Manager manager;
    GameEffects::Effects::CityGrantRandomResourceProduct effect{manager};
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    Simulation::Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    if (effect.GetTypeName() != "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT" ||
        !effect.Initialize(definition) || effect.resource != -1 ||
        effect.Apply(Simulation::Modifiers::Object{}) || effect.SupportsRemove() ||
        effect.Remove(Simulation::Modifiers::Object{}))
        throw std::runtime_error("one-shot resource product effect defaults");
}

// XP2 test 0x24d2510 CityGrantRandomResourceProduct::CityGrantRandomResourceProduct
