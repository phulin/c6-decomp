#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a6ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24361b0
    virtual ~AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled();
    // XP2 declaration 0x258bb70
    AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
