#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasScienceVP : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f3390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3440
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23f3600
    // XP2 declaration 0x23f3660
    virtual ~PlayerHasScienceVP();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnScienceVPEarnedEventHandle;  // 0x88
    GameCore::PlayerTypes m_PlayerId;  // 0x98
    GameEffects::ArgumentNumeric m_MinimumVP;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
