#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllUnitProductionModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a1960
    static const char * GetTypeName();
    // XP2 declaration 0x23a1970
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435850
    virtual ~AdjustAllUnitProductionModifier();
    // XP2 declaration 0x25746d0
    AdjustAllUnitProductionModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
