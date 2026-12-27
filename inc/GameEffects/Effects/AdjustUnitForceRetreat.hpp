#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitForceRetreat final : public GameEffects::Effects::UnitEffect {
    bool m_bForceRetreat;
public:
    // XP2 declaration 0x2357840
    static const char * GetTypeName();
    // XP2 declaration 0x2357850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357860
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23578c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23578e0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
