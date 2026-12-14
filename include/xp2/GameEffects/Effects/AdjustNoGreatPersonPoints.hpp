#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustNoGreatPersonPoints : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2290
    static const char * GetTypeName();
    // XP2 declaration 0x23d22a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437bc0
    virtual ~AdjustNoGreatPersonPoints();
    // XP2 declaration 0x25f9410
    AdjustNoGreatPersonPoints();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
