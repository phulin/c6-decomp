#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameEraAtMostExpansion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b5060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b51b0
    // XP2 declaration 0x23b5210
    virtual ~GameEraAtMostExpansion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameEraChangedEventHandle;  // 0x88
    GameCore::EraTypes m_eraDefIndex;  // 0x98
    int m_maxGameEraChronIndex;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
