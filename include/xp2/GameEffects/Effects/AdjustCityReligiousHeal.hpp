#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligiousHeal : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a38c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a38d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c10
    virtual ~AdjustCityReligiousHeal();
    // XP2 declaration 0x257d850
    AdjustCityReligiousHeal();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
