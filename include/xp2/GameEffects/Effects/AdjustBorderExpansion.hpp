#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBorderExpansion : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2344dc0
    static const char * GetTypeName();
    // XP2 declaration 0x2344dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431010
    virtual ~AdjustBorderExpansion();
    // XP2 declaration 0x246db30
    AdjustBorderExpansion();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
