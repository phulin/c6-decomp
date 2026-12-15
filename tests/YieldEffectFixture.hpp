#pragma once

#include "DefinitionContext.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::Test {

struct YieldEffectFixture {
    DefinitionContext catalog;
    GameEffects::ObjectPool pool;
    GameEffects::Instance game{pool};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    Modifiers::Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{game, std::make_shared<Modifiers::DefinitionRef>(definition), owner};

    YieldEffectFixture() {
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        auto& rows = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
        for (const char* type : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"}) {
            auto row = std::make_unique<GameCore::Definition::Yield>();
            row->SetYieldType(type);
            row->SetCollectionIndex(rows.GetCount());
            rows.push_back(std::move(row));
        }
    }

    template<class Effect>
    auto Create(const char* type, const char* amount, const char* name = "Amount") {
        static_assert(sizeof(Effect) == 16);
        definition->arguments = {{"YieldType", type}, {name, amount}};
        auto result = GameEffects::Factories::EffectFactory<Effect>().Create(params);
        if (!result || result->Apply(owner, 0) || result->Remove(owner, 0))
            throw std::runtime_error(Effect::GetTypeName());
        return std::dynamic_pointer_cast<Effect>(result);
    }
};

} // namespace Simulation::Test
