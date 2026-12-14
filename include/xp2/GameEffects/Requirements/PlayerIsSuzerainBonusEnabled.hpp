#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSuzerainBonusEnabled : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f3c50
    static const char * GetTypeName();
    // XP2 declaration 0x23f3c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3d20
    // XP2 declaration 0x23f3d80
    virtual ~PlayerIsSuzerainBonusEnabled();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerSuzerainUniqueBonusDisableChangedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
