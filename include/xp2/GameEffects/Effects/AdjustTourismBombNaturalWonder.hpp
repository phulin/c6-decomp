#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTourismBombNaturalWonder : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7280
    static const char * GetTypeName();
    // XP2 declaration 0x23d7290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24383e0
    virtual ~AdjustTourismBombNaturalWonder();
    // XP2 declaration 0x260ed60
    AdjustTourismBombNaturalWonder();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
