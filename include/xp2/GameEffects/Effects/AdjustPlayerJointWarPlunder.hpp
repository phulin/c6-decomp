#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerJointWarPlunder : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f260
    static const char * GetTypeName();
    // XP2 declaration 0x234f270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24321b0
    virtual ~AdjustPlayerJointWarPlunder();
    // XP2 declaration 0x2497d80
    AdjustPlayerJointWarPlunder();
private:
    int m_Multiplier;  // 0x8
};

} // namespace xp2::GameEffects::Effects
