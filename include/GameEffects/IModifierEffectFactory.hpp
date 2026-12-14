#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IModifierEffectFactory {
public:
    IModifierEffectFactory();
    virtual ~IModifierEffectFactory();
    virtual EffectTypeId GetTypeId() const = 0;
    virtual const char* GetTypeName() const = 0;
    virtual void GetTypeInfo(TypeInfo&) const = 0;
    virtual bool GetSupportsRemove() const = 0;
    virtual ModifierEffectReference Create(const EffectParameters&) = 0;
    virtual ValidateDefinitionResult ValidateDefinition(const ModifierDefinitionReference&) = 0;
};

} // namespace GameEffects
