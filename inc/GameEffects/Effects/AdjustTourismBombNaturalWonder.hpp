#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustTourismBombNaturalWonder final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d7280
    static const char * GetTypeName();
    // XP2 declaration 0x23d7290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d72a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7320
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7340
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
