#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllDistrictsProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23449f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430fd0
    virtual ~AdjustAllDistrictsProduction();
    // XP2 declaration 0x246d070
    AdjustAllDistrictsProduction();
private:
    int m_Amount;  // 0x8
    bool m_NotSpecialty;  // 0xc
};

} // namespace xp2::GameEffects::Effects
