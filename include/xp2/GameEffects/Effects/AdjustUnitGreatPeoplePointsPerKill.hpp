#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitGreatPeoplePointsPerKill : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2357d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433080
    virtual ~AdjustUnitGreatPeoplePointsPerKill();
    // XP2 declaration 0x24bb2b0
    AdjustUnitGreatPeoplePointsPerKill();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
