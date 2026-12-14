#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirementDefinition.hpp"

namespace xp2::GameEffects {

class SimpleRequirementDefinition : public GameEffects::IRequirementDefinition {
public:
    // XP2 declaration 0x233b720
    virtual bool Matches(GameEffects::IRequirementDefinition * other) const;
    // XP2 declaration 0x2430c80
    // XP2 declaration 0x2430cb0
    virtual ~SimpleRequirementDefinition();
private:
    GameEffects::RequirementId m_Id;  // 0x8
    GameEffects::RequirementTypeId m_TypeId;  // 0x20
    GameEffects::ArgumentList m_Arguments;  // 0x28
    int m_Impact;  // 0x40
    int m_Likeliness;  // 0x44
    int m_ProgressWeight;  // 0x48
    bool m_Inverse;  // 0x4c
    bool m_Persistent;  // 0x4d
    bool m_Reverse;  // 0x4e
    bool m_Triggered;  // 0x4f
};

} // namespace xp2::GameEffects
