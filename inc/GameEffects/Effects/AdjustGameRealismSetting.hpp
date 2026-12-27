#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GameEffect.hpp"
#include "GameEffects/GameReference.hpp"

namespace GameEffects::Effects {

class AdjustGameRealismSetting final : public GameEffects::Effects::GameEffect {
    int m_Setting;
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
};

} // namespace GameEffects::Effects
