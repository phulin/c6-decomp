#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitExtractSeaArtifacts final : public GameEffects::Effects::UnitEffect {
    bool m_Extract;
public:
    // XP2 declaration 0x2357680
    static const char * GetTypeName();
    // XP2 declaration 0x2357690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23576a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357700
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357720
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
