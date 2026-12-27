#pragma once

#include "Libraries.hpp"

#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/ModifierId.hpp"
#include "GameEffects/ModifierTypeId.hpp"
#include "GameEffects/RequirementSetId.hpp"

namespace GameEffects {

class IModifierDefinition : public std::enable_shared_from_this<GameEffects::IModifierDefinition> {
public:
    // XP2 declaration 0x243a640
    // XP2 declaration 0x243a650
    virtual ~IModifierDefinition() = default;
    virtual const GameEffects::ModifierId & GetId() const = 0;
    virtual GameEffects::ModifierTypeId GetTypeId() const = 0;
    virtual bool IsPermanent() const = 0;
    virtual bool IsRunOnce() const = 0;
    virtual bool IsNewOnly() const = 0;
    virtual bool IsRepeatable() const = 0;
    virtual uint16_t GetOwnerStackLimit() const = 0;
    virtual uint16_t GetSubjectStackLimit() const = 0;
    virtual const GameEffects::ArgumentList & GetArguments() const = 0;
    virtual GameEffects::ArgumentList & EditArguments() = 0;
    virtual const GameEffects::RequirementSetId & GetOwnerRequirementSetId() const = 0;
    virtual const GameEffects::RequirementSetId & GetSubjectRequirementSetId() const = 0;
};

} // namespace GameEffects
