#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerCultureBuildingConstructed : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6670
    static const char * GetTypeName();
    // XP2 declaration 0x23a6680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24360d0
    virtual ~AdjustPlayerEraScorePerCultureBuildingConstructed();
    // XP2 declaration 0x25895d0
    AdjustPlayerEraScorePerCultureBuildingConstructed();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
