#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerFullAccessOneStrategic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e9a0
    static const char * GetTypeName();
    // XP2 declaration 0x234e9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24320c0
    virtual ~AdjustPlayerFullAccessOneStrategic();
    // XP2 declaration 0x2495c60
    AdjustPlayerFullAccessOneStrategic();
private:
    bool m_Access;  // 0x8
};

} // namespace xp2::GameEffects::Effects
