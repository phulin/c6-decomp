#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class SimpleRequirementDefinition final : public GameEffects::IRequirementDefinition {
    GameEffects::RequirementId m_Id;
    GameEffects::RequirementTypeId m_TypeId;
    GameEffects::ArgumentList m_Arguments;
    int m_Impact;
    int m_Likeliness;
    int m_ProgressWeight;
    bool m_Inverse;
    bool m_Persistent;
    bool m_Reverse;
    bool m_Triggered;
public:
    // XP2 declaration 0x233b5c0
    SimpleRequirementDefinition(GameEffects::RequirementId && id, GameEffects::RequirementTypeId typeId, int impact, int likeliness, int progressweight, bool inverse, bool persistent, bool reverse, bool triggered, GameEffects::ArgumentList && arguments);
    SimpleRequirementDefinition(const GameEffects::SimpleRequirementDefinition &);
    SimpleRequirementDefinition(GameEffects::SimpleRequirementDefinition &&);
    GameEffects::SimpleRequirementDefinition & operator=(const GameEffects::SimpleRequirementDefinition &);
    GameEffects::SimpleRequirementDefinition & operator=(GameEffects::SimpleRequirementDefinition &&);
    // XP2 declaration 0x2430c80
    // XP2 declaration 0x2430cb0
    virtual ~SimpleRequirementDefinition() = default;
    // XP2 declaration 0x233b670
    virtual const GameEffects::RequirementId & GetId() const;
    // XP2 declaration 0x233b680
    virtual GameEffects::RequirementTypeId GetTypeId() const;
    // XP2 declaration 0x233b690
    virtual const GameEffects::ArgumentList & GetArguments() const;
    // XP2 declaration 0x233b6a0
    virtual GameEffects::ArgumentList & EditArguments();
    // XP2 declaration 0x233b6b0
    virtual int GetImpact() const;
    // XP2 declaration 0x233b6c0
    virtual int GetLikeliness() const;
    // XP2 declaration 0x233b6d0
    virtual int GetProgressWeight() const;
    // XP2 declaration 0x233b6e0
    virtual bool IsInverse() const;
    // XP2 declaration 0x233b6f0
    virtual bool IsPersistent() const;
    // XP2 declaration 0x233b700
    virtual bool IsReverse() const;
    // XP2 declaration 0x233b710
    virtual bool IsTriggered() const;
    // XP2 declaration 0x233b720
    virtual bool Matches(GameEffects::IRequirementDefinition * other) const;
};

} // namespace GameEffects
