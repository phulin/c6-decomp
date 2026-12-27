#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitAdvancedCoastalRaid final : public GameEffects::Effects::UnitEffect {
    bool m_UseAdvancedCoastalRaid;
public:
    // XP2 declaration 0x23d75f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7670
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d76a0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
