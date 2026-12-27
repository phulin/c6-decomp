#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnterForeignLands final : public GameEffects::Effects::UnitEffect {
    bool m_Enter;
public:
    // XP2 declaration 0x2357040
    static const char * GetTypeName();
    // XP2 declaration 0x2357050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357060
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23570c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23570e0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
