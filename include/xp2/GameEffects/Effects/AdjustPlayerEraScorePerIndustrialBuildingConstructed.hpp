#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerIndustrialBuildingConstructed : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6c60
    static const char * GetTypeName();
    // XP2 declaration 0x23a6c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436170
    virtual ~AdjustPlayerEraScorePerIndustrialBuildingConstructed();
    // XP2 declaration 0x258b0b0
    AdjustPlayerEraScorePerIndustrialBuildingConstructed();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
