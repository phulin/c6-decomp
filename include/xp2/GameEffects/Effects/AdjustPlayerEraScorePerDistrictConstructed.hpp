#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerDistrictConstructed : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6a00
    static const char * GetTypeName();
    // XP2 declaration 0x23a6a10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436130
    virtual ~AdjustPlayerEraScorePerDistrictConstructed();
    // XP2 declaration 0x258a5f0
    AdjustPlayerEraScorePerDistrictConstructed();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
