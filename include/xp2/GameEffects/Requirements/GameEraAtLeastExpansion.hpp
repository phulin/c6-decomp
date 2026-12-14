#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameEraAtLeastExpansion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b4de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b4f30
    // XP2 declaration 0x23b4f90
    virtual ~GameEraAtLeastExpansion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameEraChangedEventHandle;  // 0x88
    GameCore::EraTypes m_eraDefIndex;  // 0x98
    int m_minGameEraChronIndex;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
