#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBlockEntryUnitType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23ce080
    static const char * GetTypeName();
    // XP2 declaration 0x23ce090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24374f0
    virtual ~AdjustBlockEntryUnitType();
    // XP2 declaration 0x25e7480
    AdjustBlockEntryUnitType();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
