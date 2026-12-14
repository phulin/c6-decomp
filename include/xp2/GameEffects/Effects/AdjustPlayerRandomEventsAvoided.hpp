#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerRandomEventsAvoided : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4220
    static const char * GetTypeName();
    // XP2 declaration 0x23d4230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437f40
    virtual ~AdjustPlayerRandomEventsAvoided();
    // XP2 declaration 0x26025d0
    AdjustPlayerRandomEventsAvoided();
private:
    GameCore::RandomEventTypes m_Event;  // 0x8
};

} // namespace xp2::GameEffects::Effects
