#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerAllianceLevelWithPlayer : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b6e60
    // XP2 declaration 0x23b6ec0
    virtual ~PlayerAllianceLevelWithPlayer();
    // XP2 declaration 0x23b6ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23b6ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_Amount;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceLevelIncreasedHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
