#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerCorpsKilled : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a6540
    static const char * GetTypeName();
    // XP2 declaration 0x23a6550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24360b0
    virtual ~AdjustPlayerEraScorePerCorpsKilled();
    // XP2 declaration 0x2589070
    AdjustPlayerEraScorePerCorpsKilled();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
