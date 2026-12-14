#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class FriendlyCityOccupied : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2379dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379e90
    // XP2 declaration 0x2379ef0
    virtual ~FriendlyCityOccupied();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
