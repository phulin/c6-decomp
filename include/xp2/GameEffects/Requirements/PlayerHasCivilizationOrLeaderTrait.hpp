#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasCivilizationOrLeaderTrait : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2380280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2380320
    virtual ~PlayerHasCivilizationOrLeaderTrait();
    // XP2 declaration 0x25210d0
    PlayerHasCivilizationOrLeaderTrait();
private:
    const char * m_szTrait;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
