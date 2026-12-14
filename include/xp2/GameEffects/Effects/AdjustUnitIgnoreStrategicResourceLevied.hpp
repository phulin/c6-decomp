#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreStrategicResourceLevied : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d8010
    static const char * GetTypeName();
    // XP2 declaration 0x23d8020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24385d0
    virtual ~AdjustUnitIgnoreStrategicResourceLevied();
    // XP2 declaration 0x26138a0
    AdjustUnitIgnoreStrategicResourceLevied();
private:
    bool m_Ignore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
