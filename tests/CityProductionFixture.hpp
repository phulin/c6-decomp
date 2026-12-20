#pragma once

#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::Test {

struct CityProductionFixture : ConstructionFixture {
    DefinitionContext catalog{game};
    CityTransfer::World transfers{cities};
    CityTransfer::Player player{transfers, 0};
    CityTransfer::Roster roster{player};
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameEffects::Instance effects{objects.pool};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    std::shared_ptr<Modifiers::DefinitionRef> ref = std::make_shared<Modifiers::DefinitionRef>(definition);
    std::shared_ptr<GameEffects::Objects::ModifierObject> owner =
        std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{effects, ref, owner};
    GameEffects::ModifierObjectReference subject = std::make_shared<GameEffects::Objects::City>(objects, &city, 0, 0);

    CityProductionFixture() {
        game.player_to_index[0] = game.player_to_id[0] = 0;
        processor.players[0].valid = true;
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    }
};

} // namespace Simulation::Test
