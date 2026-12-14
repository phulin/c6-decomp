#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerGreatPersonEarned : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6b30
    static const char * GetTypeName();
    // XP2 declaration 0x23a6b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436150
    virtual ~AdjustPlayerEraScorePerGreatPersonEarned();
    // XP2 declaration 0x258ab50
    AdjustPlayerEraScorePerGreatPersonEarned();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
