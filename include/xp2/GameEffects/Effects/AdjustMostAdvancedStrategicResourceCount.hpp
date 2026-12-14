#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustMostAdvancedStrategicResourceCount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d1eb0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b80
    virtual ~AdjustMostAdvancedStrategicResourceCount();
    // XP2 declaration 0x25f8950
    AdjustMostAdvancedStrategicResourceCount();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
