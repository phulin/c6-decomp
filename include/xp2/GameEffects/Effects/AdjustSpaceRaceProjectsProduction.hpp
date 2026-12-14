#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSpaceRaceProjectsProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2354080
    static const char * GetTypeName();
    // XP2 declaration 0x2354090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24329a0
    virtual ~AdjustSpaceRaceProjectsProduction();
    // XP2 declaration 0x24ab9e0
    AdjustSpaceRaceProjectsProduction();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
