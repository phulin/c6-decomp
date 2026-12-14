#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDuplicateFirstInfluenceToken : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234b200
    static const char * GetTypeName();
    // XP2 declaration 0x234b210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a60
    virtual ~AdjustDuplicateFirstInfluenceToken();
    // XP2 declaration 0x2486450
    AdjustDuplicateFirstInfluenceToken();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
