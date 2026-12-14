#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAdvancedCoastalRaid : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d75f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438440
    virtual ~AdjustUnitAdvancedCoastalRaid();
    // XP2 declaration 0x260fd80
    AdjustUnitAdvancedCoastalRaid();
private:
    bool m_UseAdvancedCoastalRaid;  // 0x8
};

} // namespace xp2::GameEffects::Effects
