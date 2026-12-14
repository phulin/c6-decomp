#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerYieldChangePerUsedInfluenceToken : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352970
    static const char * GetTypeName();
    // XP2 declaration 0x2352980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432720
    virtual ~AdjustPlayerYieldChangePerUsedInfluenceToken();
    // XP2 declaration 0x24a5b70
    AdjustPlayerYieldChangePerUsedInfluenceToken();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
