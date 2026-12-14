#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerJointWarExperience : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f180
    static const char * GetTypeName();
    // XP2 declaration 0x234f190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432190
    virtual ~AdjustPlayerJointWarExperience();
    // XP2 declaration 0x2497820
    AdjustPlayerJointWarExperience();
private:
    int m_Range;  // 0x8
};

} // namespace xp2::GameEffects::Effects
