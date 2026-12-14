#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameEraIs : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b52e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5430
    // XP2 declaration 0x23b5490
    virtual ~GameEraIs();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameEraChangedEventHandle;  // 0x88
    GameCore::EraTypes m_eraDefIndex;  // 0x98
    int m_iGameEraIs;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
