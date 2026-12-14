#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllProjectsProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2344c00
    static const char * GetTypeName();
    // XP2 declaration 0x2344c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ff0
    virtual ~AdjustAllProjectsProduction();
    // XP2 declaration 0x246d5d0
    AdjustAllProjectsProduction();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
