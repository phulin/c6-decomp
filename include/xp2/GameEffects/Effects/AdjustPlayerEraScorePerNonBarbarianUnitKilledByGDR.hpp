#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d35e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d35f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437de0
    virtual ~AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR();
    // XP2 declaration 0x25feab0
    AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
