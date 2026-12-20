#include "Simulation/Modifiers/EffectFactory.hpp"

namespace Simulation::Modifiers {

EffectFactory BindEffectFactory(GameEffects::Instance& game,
                                       const std::shared_ptr<GameEffects::IModifierEffectFactory>& factory) {
    EffectFactory binding;
    binding.native = factory;
    binding.type = factory->GetTypeId();
    binding.create = [&game, factory](const Definition& definition, const Object& owner) -> std::optional<Effect> {
        if (!definition) return {};
        auto product = factory->Create({game, std::make_shared<DefinitionRef>(definition), owner});
        if (!product) return {};
        return BindEffect(product);
    };
    binding.validate = [factory](const Definition& definition) {
        return int(factory->ValidateDefinition(definition ? std::make_shared<DefinitionRef>(definition) : nullptr));
    };
    return binding;
}

void BindFactory(ModifierRegistry& registry, GameEffects::Instance& game,
                        const std::shared_ptr<GameEffects::IModifierEffectFactory>& factory) {
    registry.effects.push_back(std::make_shared<EffectFactory>(BindEffectFactory(game, factory)));
}

} // namespace Simulation::Modifiers
