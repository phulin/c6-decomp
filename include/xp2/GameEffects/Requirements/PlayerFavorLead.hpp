#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerFavorLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f2af0
    static const char * GetTypeName();
    // XP2 declaration 0x23f2b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2ca0
    // XP2 declaration 0x23f2d00
    virtual ~PlayerFavorLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_Ratio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
