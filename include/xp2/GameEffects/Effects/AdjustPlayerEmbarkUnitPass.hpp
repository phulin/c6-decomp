#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEmbarkUnitPass : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234e4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432020
    virtual ~AdjustPlayerEmbarkUnitPass();
    // XP2 declaration 0x2494180
    AdjustPlayerEmbarkUnitPass();
private:
    GameCore::UnitTypes m_Unit;  // 0x8
};

} // namespace xp2::GameEffects::Effects
