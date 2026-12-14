#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerArmyKilled : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5f50
    static const char * GetTypeName();
    // XP2 declaration 0x23a5f60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436010
    virtual ~AdjustPlayerEraScorePerArmyKilled();
    // XP2 declaration 0x2587590
    AdjustPlayerEraScorePerArmyKilled();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
