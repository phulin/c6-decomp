#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerEraAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237dfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237e0f0
    // XP2 declaration 0x237e150
    virtual ~PlayerEraAtLeast();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerChangedEraHandle;  // 0x88
    GameCore::EraTypes m_EraType;  // 0x98
    int m_EraChronologyIndex;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
