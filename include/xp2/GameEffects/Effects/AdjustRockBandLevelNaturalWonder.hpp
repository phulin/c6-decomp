#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRockBandLevelNaturalWonder : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6980
    static const char * GetTypeName();
    // XP2 declaration 0x23d6990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24382c0
    virtual ~AdjustRockBandLevelNaturalWonder();
    // XP2 declaration 0x260bd00
    AdjustRockBandLevelNaturalWonder();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
