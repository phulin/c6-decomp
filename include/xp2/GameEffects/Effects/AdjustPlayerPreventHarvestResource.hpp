#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerPreventHarvestResource : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4140
    static const char * GetTypeName();
    // XP2 declaration 0x23d4150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437f20
    virtual ~AdjustPlayerPreventHarvestResource();
    // XP2 declaration 0x2602070
    AdjustPlayerPreventHarvestResource();
private:
    bool m_bEnable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
