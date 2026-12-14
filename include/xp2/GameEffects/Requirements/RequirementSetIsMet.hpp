#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class RequirementSetIsMet : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23911e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23913a0
    // XP2 declaration 0x2391430
    virtual ~RequirementSetIsMet();
private:
    GameEffects::RequirementSetReference m_RequirementSet;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnRequirementSetStateChangedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
