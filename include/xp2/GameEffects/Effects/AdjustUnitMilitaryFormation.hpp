#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitMilitaryFormation : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23596e0
    static const char * GetTypeName();
    // XP2 declaration 0x23596f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24332f0
    virtual ~AdjustUnitMilitaryFormation();
    // XP2 declaration 0x24c1380
    AdjustUnitMilitaryFormation();
private:
    GameCore::MilitaryFormationTypes m_eFormationType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
