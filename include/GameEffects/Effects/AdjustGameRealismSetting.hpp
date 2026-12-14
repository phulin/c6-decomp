#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustGameRealismSetting : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x23d04a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d04b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d04c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d0530
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x23d0550
    virtual bool Remove(GameEffects::GameReference object);
    // XP2 declaration 0x2437930
    virtual ~AdjustGameRealismSetting();
    // XP2 declaration 0x25f2b00
    static void Construct();
private:
    int m_Setting;  // 0x8
};

} // namespace GameEffects::Effects
