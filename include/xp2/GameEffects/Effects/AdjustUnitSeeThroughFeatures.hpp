#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitSeeThroughFeatures : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b2e0
    static const char * GetTypeName();
    // XP2 declaration 0x235b2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433680
    virtual ~AdjustUnitSeeThroughFeatures();
    // XP2 declaration 0x24c8590
    AdjustUnitSeeThroughFeatures();
private:
    int m_bCanSee;  // 0x8
};

} // namespace xp2::GameEffects::Effects
