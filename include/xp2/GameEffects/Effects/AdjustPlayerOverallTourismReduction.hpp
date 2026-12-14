#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerOverallTourismReduction : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3ef0
    static const char * GetTypeName();
    // XP2 declaration 0x23d3f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ee0
    virtual ~AdjustPlayerOverallTourismReduction();
    // XP2 declaration 0x26015b0
    AdjustPlayerOverallTourismReduction();
private:
    int m_iModifier;  // 0x8
};

} // namespace xp2::GameEffects::Effects
