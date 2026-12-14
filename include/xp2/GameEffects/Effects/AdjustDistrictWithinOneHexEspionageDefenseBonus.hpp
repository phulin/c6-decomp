#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictWithinOneHexEspionageDefenseBonus : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234add0
    static const char * GetTypeName();
    // XP2 declaration 0x234ade0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24319e0
    virtual ~AdjustDistrictWithinOneHexEspionageDefenseBonus();
    // XP2 declaration 0x2484ed0
    AdjustDistrictWithinOneHexEspionageDefenseBonus();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
