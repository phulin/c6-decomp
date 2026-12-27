#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitSeeHidden final : public GameEffects::Effects::UnitEffect {
    bool m_bSeeHidden;
public:
    // XP2 declaration 0x235b220
    static const char * GetTypeName();
    // XP2 declaration 0x235b230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235b240
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235b2a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235b2c0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
