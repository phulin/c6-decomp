#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerUnitBuildDisabled : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23aec80
    static const char * GetTypeName();
    // XP2 declaration 0x23aec90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436e10
    virtual ~PlayerUnitBuildDisabled();
    // XP2 declaration 0x25a24d0
    PlayerUnitBuildDisabled();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
