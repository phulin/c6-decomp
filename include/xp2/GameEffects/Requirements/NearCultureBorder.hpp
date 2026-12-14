#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class NearCultureBorder : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b5ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5ca0
    // XP2 declaration 0x23b5d00
    virtual ~NearCultureBorder();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
    int m_AllowedDistance;  // 0x98
    int m_NumberUnits;  // 0x9c
    int m_iNumberOfTurnsToIgnoreTroopsAfterLiberation;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
