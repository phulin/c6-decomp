#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class IRequirementDefinition {
public:
    IRequirementDefinition();
    virtual ~IRequirementDefinition();
    virtual const RequirementId& GetId() const = 0;
    virtual RequirementTypeId GetTypeId() const = 0;
    virtual const ArgumentList& GetArguments() const = 0;
    virtual ArgumentList& EditArguments() = 0;
};

} // namespace GameEffects
