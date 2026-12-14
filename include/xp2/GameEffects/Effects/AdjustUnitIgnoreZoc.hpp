#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreZoc : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359240
    static const char * GetTypeName();
    // XP2 declaration 0x2359250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433220
    virtual ~AdjustUnitIgnoreZoc();
    // XP2 declaration 0x24bf8a0
    AdjustUnitIgnoreZoc();
private:
    int m_Ignore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
