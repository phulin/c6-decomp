#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class BecomeCitySuzerain : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235e720
    static const char * GetTypeName();
    // XP2 declaration 0x235e730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433b40
    virtual ~BecomeCitySuzerain();
    // XP2 declaration 0x24d14d0
    BecomeCitySuzerain();
private:
    bool m_bRemoveOthers;  // 0x8
};

} // namespace xp2::GameEffects::Effects
