#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitIgnoreShores final : public GameEffects::Effects::UnitEffect {
    bool m_Ignore;
public:
    // XP2 declaration 0x2358b30
    static const char * GetTypeName();
    // XP2 declaration 0x2358b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2358b50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358bb0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2358bd0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
