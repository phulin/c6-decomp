#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitIgnoreRangedVsDistrictPenalty final : public GameEffects::Effects::UnitEffect {
    bool m_bIgnore;
public:
    // XP2 declaration 0x23d7f40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7f60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7fc0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7fe0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
