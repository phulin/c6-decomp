#pragma once

#include "Libraries.hpp"

#include "GameEffects/CollectionTypeId.hpp"
#include "GameEffects/EffectTypeId.hpp"
#include "GameEffects/ModifierDefinitionReference.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierReference.hpp"
#include "GameEffects/ValidateDefinitionResult.hpp"

namespace GameEffects {

class IModifierFactory {
public:
    // XP2 declaration 0x2430a60
    // XP2 declaration 0x2438fb0
    virtual ~IModifierFactory() = default;
    virtual GameEffects::ModifierReference Create(const GameEffects::ModifierObjectReference &, const GameEffects::ModifierDefinitionReference &) = 0;
    virtual bool ExtendArguments(GameEffects::ModifierDefinitionReference &) const = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference &) const = 0;
    virtual GameEffects::CollectionTypeId GetCollectionTypeId() const = 0;
    virtual GameEffects::EffectTypeId GetEffectTypeId() const = 0;
};

} // namespace GameEffects
