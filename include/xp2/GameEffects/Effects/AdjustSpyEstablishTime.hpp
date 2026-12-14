#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSpyEstablishTime : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2354250
    static const char * GetTypeName();
    // XP2 declaration 0x2354260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24329c0
    virtual ~AdjustSpyEstablishTime();
    // XP2 declaration 0x24abf40
    AdjustSpyEstablishTime();
private:
    int m_iReductionPercent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
