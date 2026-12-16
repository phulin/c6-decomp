#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IModifierDefinition : public std::enable_shared_from_this<IModifierDefinition> {
public:
    IModifierDefinition();
    virtual ~IModifierDefinition();
    virtual const ModifierId& GetId() const = 0;
    virtual GameEffects::ModifierTypeId GetTypeId() const = 0;
    virtual bool IsPermanent() const = 0;
    virtual bool IsRunOnce() const = 0;
    virtual bool IsNewOnly() const = 0;
    virtual bool IsRepeatable() const = 0;
    virtual std::uint16_t GetOwnerStackLimit() const = 0;
    virtual std::uint16_t GetSubjectStackLimit() const = 0;
    virtual const GameEffects::ArgumentList& GetArguments() const = 0;
    virtual GameEffects::ArgumentList& EditArguments() = 0;
    virtual const RequirementSetId& GetOwnerRequirementSetId() const = 0;
    virtual const RequirementSetId& GetSubjectRequirementSetId() const = 0;
};

} // namespace GameEffects
