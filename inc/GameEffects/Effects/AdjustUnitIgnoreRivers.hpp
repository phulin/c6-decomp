#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitIgnoreRivers final : public GameEffects::Effects::UnitEffect {
    int m_Ignore;
public:
    // XP2 declaration 0x2358a40
    static const char * GetTypeName();
    // XP2 declaration 0x2358a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2358a60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358ad0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2358b00
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
