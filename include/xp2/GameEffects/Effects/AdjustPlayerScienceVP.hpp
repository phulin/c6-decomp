#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerScienceVP : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4b30
    static const char * GetTypeName();
    // XP2 declaration 0x23d4b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4b50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4be0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4c20
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2437fc0
    virtual ~AdjustPlayerScienceVP();
    // XP2 declaration 0x2603bb0
    AdjustPlayerScienceVP();
private:
    GameCore::FixedPoint m_xAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
