#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerCivicBoost : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a62e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a62f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436070
    virtual ~AdjustPlayerEraScorePerCivicBoost();
    // XP2 declaration 0x25885b0
    AdjustPlayerEraScorePerCivicBoost();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
