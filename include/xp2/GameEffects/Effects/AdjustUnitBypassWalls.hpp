#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitBypassWalls : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355a40
    static const char * GetTypeName();
    // XP2 declaration 0x2355a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432c80
    virtual ~AdjustUnitBypassWalls();
    // XP2 declaration 0x24b26c0
    AdjustUnitBypassWalls();
private:
    bool m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
