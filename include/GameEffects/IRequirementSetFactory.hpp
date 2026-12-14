#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IRequirementSetFactory {
public:
    IRequirementSetFactory();
    virtual ~IRequirementSetFactory();
    virtual const char* GetTypeName() const = 0;
    virtual void GetTypeInfo(TypeInfo&) const = 0;
    virtual RequirementSetReference Create(const RequirementSetParameters&) = 0;
    virtual ValidateDefinitionResult ValidateDefinition(const RequirementSetDefinitionReference&) const = 0;
};

} // namespace GameEffects
