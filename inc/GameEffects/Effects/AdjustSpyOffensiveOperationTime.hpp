#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustSpyOffensiveOperationTime final : public GameEffects::Effects::UnitEffect {
    int m_iReductionPercent;
public:
    // XP2 declaration 0x23a8720
    static const char * GetTypeName();
    // XP2 declaration 0x23a8730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a8740
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a87c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a8850
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
