#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IRequirementDefinition {
public:
    IRequirementDefinition();
    virtual ~IRequirementDefinition();
    virtual const RequirementId& GetId() const = 0;
    virtual RequirementTypeId GetTypeId() const = 0;
    virtual const ArgumentList& GetArguments() const = 0;
    virtual ArgumentList& EditArguments() = 0;
    virtual int GetImpact() const = 0;
    virtual int GetLikeliness() const = 0;
    virtual int GetProgressWeight() const = 0;
    virtual bool IsInverse() const = 0;
    virtual bool IsPersistent() const = 0;
    virtual bool IsReverse() const = 0;
    virtual bool IsTriggered() const = 0;
    virtual bool Matches(IRequirementDefinition*) const = 0;
};

} // namespace GameEffects
