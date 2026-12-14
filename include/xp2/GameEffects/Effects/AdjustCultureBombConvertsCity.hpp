#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCultureBombConvertsCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2349db0
    static const char * GetTypeName();
    // XP2 declaration 0x2349dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349dd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349e40
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2349e60
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x24317f0
    virtual ~AdjustCultureBombConvertsCity();
    // XP2 declaration 0x2480300
    AdjustCultureBombConvertsCity();
private:
    bool m_bConvertsCity;  // 0x8
};

} // namespace xp2::GameEffects::Effects
