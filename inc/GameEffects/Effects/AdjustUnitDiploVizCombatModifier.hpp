#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitDiploVizCombatModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
    bool m_bDeltaWithOpponent;
public:
    // XP2 declaration 0x23a9200
    static const char * GetTypeName();
    // XP2 declaration 0x23a9210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9220
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a92d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a9310
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
