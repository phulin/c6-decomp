#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreCliffWalls : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358850
    static const char * GetTypeName();
    // XP2 declaration 0x2358860
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433180
    virtual ~AdjustUnitIgnoreCliffWalls();
    // XP2 declaration 0x24bddb0
    AdjustUnitIgnoreCliffWalls();
private:
    bool m_Ignore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
