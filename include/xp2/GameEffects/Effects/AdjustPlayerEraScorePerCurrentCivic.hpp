#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerCurrentCivic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a67a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a67b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24360f0
    virtual ~AdjustPlayerEraScorePerCurrentCivic();
    // XP2 declaration 0x2589b30
    AdjustPlayerEraScorePerCurrentCivic();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
