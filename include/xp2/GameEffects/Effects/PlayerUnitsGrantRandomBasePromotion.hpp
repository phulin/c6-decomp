#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerUnitsGrantRandomBasePromotion : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370e50
    static const char * GetTypeName();
    // XP2 declaration 0x2370e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434d10
    virtual ~PlayerUnitsGrantRandomBasePromotion();
    // XP2 declaration 0x24f96c0
    PlayerUnitsGrantRandomBasePromotion();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
