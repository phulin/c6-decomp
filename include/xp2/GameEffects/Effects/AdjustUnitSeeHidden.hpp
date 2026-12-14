#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitSeeHidden : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b220
    static const char * GetTypeName();
    // XP2 declaration 0x235b230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433660
    virtual ~AdjustUnitSeeHidden();
    // XP2 declaration 0x24c8030
    AdjustUnitSeeHidden();
private:
    bool m_bSeeHidden;  // 0x8
};

} // namespace xp2::GameEffects::Effects
