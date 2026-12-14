#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDuplicateInfluenceTokenWhenRivalGovernment : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234b320
    static const char * GetTypeName();
    // XP2 declaration 0x234b330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a80
    virtual ~AdjustDuplicateInfluenceTokenWhenRivalGovernment();
    // XP2 declaration 0x24869b0
    AdjustDuplicateInfluenceTokenWhenRivalGovernment();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
