#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerMaxWarmongerPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f420
    static const char * GetTypeName();
    // XP2 declaration 0x234f430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24321f0
    virtual ~AdjustPlayerMaxWarmongerPercent();
    // XP2 declaration 0x2498840
    AdjustPlayerMaxWarmongerPercent();
private:
    int m_MaxPercent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
