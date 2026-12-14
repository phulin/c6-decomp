#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTourismBombRange : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7360
    static const char * GetTypeName();
    // XP2 declaration 0x23d7370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438400
    virtual ~AdjustTourismBombRange();
    // XP2 declaration 0x260f2c0
    AdjustTourismBombRange();
private:
    int m_iRange;  // 0x8
    int m_iModifier;  // 0xc
};

} // namespace xp2::GameEffects::Effects
