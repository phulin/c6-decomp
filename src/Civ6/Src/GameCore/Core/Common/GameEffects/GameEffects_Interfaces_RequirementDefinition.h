#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class IRequirementDefinition {
public:
    // XP2 declaration 0x243a710
    // XP2 declaration 0x243a720
    virtual ~IRequirementDefinition() = default;
    virtual const GameEffects::RequirementId & GetId() const = 0;
    virtual GameEffects::RequirementTypeId GetTypeId() const = 0;
    virtual const GameEffects::ArgumentList & GetArguments() const = 0;
    virtual GameEffects::ArgumentList & EditArguments() = 0;
    virtual int GetImpact() const = 0;
    virtual int GetLikeliness() const = 0;
    virtual int GetProgressWeight() const = 0;
    virtual bool IsInverse() const = 0;
    virtual bool IsPersistent() const = 0;
    virtual bool IsReverse() const = 0;
    virtual bool IsTriggered() const = 0;
    virtual bool Matches(GameEffects::IRequirementDefinition *) const = 0;
};

} // namespace GameEffects
