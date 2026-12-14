#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTourism : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2350d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432450
    virtual ~AdjustPlayerTourism();
    // XP2 declaration 0x249e580
    AdjustPlayerTourism();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
