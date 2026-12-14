#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDuplicateInfluenceTokenWhenTradeRouteTo : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234b400
    static const char * GetTypeName();
    // XP2 declaration 0x234b410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431aa0
    virtual ~AdjustDuplicateInfluenceTokenWhenTradeRouteTo();
    // XP2 declaration 0x2486f10
    AdjustDuplicateInfluenceTokenWhenTradeRouteTo();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
