#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameEraAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a010
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x237a240
    // XP2 declaration 0x237a2a0
    virtual ~GameEraAtLeast();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerChangeEraEventHandle;  // 0x88
    GameCore::EraTypes m_eraDefIndex;  // 0x98
    int m_minGameEraChronIndex;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
