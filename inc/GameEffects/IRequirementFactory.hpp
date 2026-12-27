#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementDefinitionReference.hpp"
#include "GameEffects/RequirementReference.hpp"
#include "GameEffects/ValidateDefinitionResult.hpp"

namespace GameEffects {

class IRequirementFactory {
public:
    // XP2 declaration 0x2450500
    // XP2 declaration 0x25cead0
    virtual ~IRequirementFactory() = default;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters &) = 0;
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference &) const = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference &) const = 0;
};

} // namespace GameEffects
