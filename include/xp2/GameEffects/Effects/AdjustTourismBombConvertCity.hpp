#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTourismBombConvertCity : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6fa0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438380
    virtual ~AdjustTourismBombConvertCity();
    // XP2 declaration 0x260dd40
    AdjustTourismBombConvertCity();
private:
    bool m_bConvert;  // 0x8
};

} // namespace xp2::GameEffects::Effects
