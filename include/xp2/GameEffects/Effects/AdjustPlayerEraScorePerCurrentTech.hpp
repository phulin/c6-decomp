#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerCurrentTech : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a68d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a68e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436110
    virtual ~AdjustPlayerEraScorePerCurrentTech();
    // XP2 declaration 0x258a090
    AdjustPlayerEraScorePerCurrentTech();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
