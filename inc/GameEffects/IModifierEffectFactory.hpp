#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/EffectTypeId.hpp"
#include "GameEffects/ModifierDefinitionReference.hpp"
#include "GameEffects/ModifierEffectReference.hpp"
#include "GameEffects/ValidateDefinitionResult.hpp"

namespace GameEffects {

class IModifierEffectFactory {
public:
    // XP2 declaration 0x243fb90
    // XP2 declaration 0x24b4390
    virtual ~IModifierEffectFactory() = default;
    virtual GameEffects::EffectTypeId GetTypeId() const = 0;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual bool GetSupportsRemove() const = 0;
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters &) = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference &) = 0;
};

} // namespace GameEffects
