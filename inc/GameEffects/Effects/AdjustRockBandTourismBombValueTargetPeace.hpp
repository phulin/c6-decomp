#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustRockBandTourismBombValueTargetPeace final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d6a60
    static const char * GetTypeName();
    // XP2 declaration 0x23d6a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6a80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6b00
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d6b20
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
