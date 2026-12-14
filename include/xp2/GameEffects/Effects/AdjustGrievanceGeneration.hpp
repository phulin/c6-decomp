#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGrievanceGeneration : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d15e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d15f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437aa0
    virtual ~AdjustGrievanceGeneration();
    // XP2 declaration 0x25f6330
    AdjustGrievanceGeneration();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
