#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCitySiegeProtection : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a3b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c70
    virtual ~AdjustCitySiegeProtection();
    // XP2 declaration 0x257e870
    AdjustCitySiegeProtection();
private:
    bool b_Protected;  // 0x8
};

} // namespace xp2::GameEffects::Effects
