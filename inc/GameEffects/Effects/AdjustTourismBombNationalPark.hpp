#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustTourismBombNationalPark final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d71a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d71b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d71c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7240
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7260
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
