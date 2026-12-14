#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GameEffect.hpp"

namespace xp2::GameEffects::Effects {

class TriggerGameMechanic : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x2371a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434de0
    // XP2 declaration 0x2434e10
    virtual ~TriggerGameMechanic();
    // XP2 declaration 0x24fb2f0
    TriggerGameMechanic();
private:
    GameCore::LocalizationString m_MechanicName;  // 0x8
};

} // namespace xp2::GameEffects::Effects
