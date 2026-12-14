#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerAerodromeBuildingConstructed : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5e20
    static const char * GetTypeName();
    // XP2 declaration 0x23a5e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ff0
    virtual ~AdjustPlayerEraScorePerAerodromeBuildingConstructed();
    // XP2 declaration 0x2587030
    AdjustPlayerEraScorePerAerodromeBuildingConstructed();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
