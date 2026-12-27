#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitIgnoreResourceMaintenance final : public GameEffects::Effects::UnitEffect {
    bool m_bIgnore;
public:
    // XP2 declaration 0x2358920
    static const char * GetTypeName();
    // XP2 declaration 0x2358930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23589a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358a00
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2358a20
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
