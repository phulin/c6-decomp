#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustTourismBombRange final : public GameEffects::Effects::UnitEffect {
    int m_iRange;
    int m_iModifier;
public:
    // XP2 declaration 0x23d7360
    static const char * GetTypeName();
    // XP2 declaration 0x23d7370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7380
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7450
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7490
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
