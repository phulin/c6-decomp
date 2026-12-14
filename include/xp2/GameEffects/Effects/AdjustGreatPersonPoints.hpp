#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatPersonPoints : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234d2e0
    static const char * GetTypeName();
    // XP2 declaration 0x234d2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e40
    virtual ~AdjustGreatPersonPoints();
    // XP2 declaration 0x248f090
    AdjustGreatPersonPoints();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
