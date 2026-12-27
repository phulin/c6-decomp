#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementSetParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementSetDefinitionReference.hpp"
#include "GameEffects/RequirementSetReference.hpp"
#include "GameEffects/ValidateDefinitionResult.hpp"

namespace GameEffects {

class IRequirementSetFactory {
public:
    // XP2 declaration 0x244d020
    // XP2 declaration 0x244d160
    virtual ~IRequirementSetFactory() = default;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters &) = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference &) const = 0;
};

} // namespace GameEffects
