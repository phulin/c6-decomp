#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitHolyCitiesCombatModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x2358770
    static const char * GetTypeName();
    // XP2 declaration 0x2358780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2358790
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358810
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2358830
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
