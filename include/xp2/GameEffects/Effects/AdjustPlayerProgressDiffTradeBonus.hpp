#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerProgressDiffTradeBonus : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f9a0
    static const char * GetTypeName();
    // XP2 declaration 0x234f9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24322b0
    virtual ~AdjustPlayerProgressDiffTradeBonus();
    // XP2 declaration 0x249a880
    AdjustPlayerProgressDiffTradeBonus();
private:
    int m_iTechCivicsPerYield;  // 0x8
};

} // namespace xp2::GameEffects::Effects
