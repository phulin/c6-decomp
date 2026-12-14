#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IRequirementSetDefinition {
public:
    IRequirementSetDefinition();
    virtual ~IRequirementSetDefinition();
    virtual const RequirementSetId& GetId() const = 0;
    virtual RequirementSetTypeId GetTypeId() const = 0;
    virtual const std::vector<RequirementId>& GetRequirements() const = 0;
};

} // namespace GameEffects
