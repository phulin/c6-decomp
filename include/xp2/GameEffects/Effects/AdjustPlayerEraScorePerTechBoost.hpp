#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerTechBoost : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a7250
    static const char * GetTypeName();
    // XP2 declaration 0x23a7260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436210
    virtual ~AdjustPlayerEraScorePerTechBoost();
    // XP2 declaration 0x258cb90
    AdjustPlayerEraScorePerTechBoost();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
