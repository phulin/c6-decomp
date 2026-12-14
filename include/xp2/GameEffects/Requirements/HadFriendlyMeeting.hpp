#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class HadFriendlyMeeting : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237aad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237ab90
    // XP2 declaration 0x237abf0
    virtual ~HadFriendlyMeeting();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayersMetHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
