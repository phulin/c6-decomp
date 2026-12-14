#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IRequirementFactory {
public:
    IRequirementFactory();
    virtual ~IRequirementFactory();
    virtual const char* GetTypeName() const = 0;
    virtual void GetTypeInfo(TypeInfo&) const = 0;
    virtual RequirementReference Create(const RequirementParameters&) = 0;
    virtual bool ExtendArguments(RequirementDefinitionReference&) const = 0;
    virtual ValidateDefinitionResult ValidateDefinition(const RequirementDefinitionReference&) const = 0;
};

} // namespace GameEffects
