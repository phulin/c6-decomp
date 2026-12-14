#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitGreatPeoplePointsPerKillStrength : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357e60
    static const char * GetTypeName();
    // XP2 declaration 0x2357e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24330a0
    virtual ~AdjustUnitGreatPeoplePointsPerKillStrength();
    // XP2 declaration 0x24bb810
    AdjustUnitGreatPeoplePointsPerKillStrength();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
