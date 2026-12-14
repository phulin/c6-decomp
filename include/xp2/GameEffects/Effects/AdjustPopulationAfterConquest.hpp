#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPopulationAfterConquest : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d60f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24381c0
    virtual ~AdjustPopulationAfterConquest();
    // XP2 declaration 0x2609200
    AdjustPopulationAfterConquest();
private:
    int m_Percent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
