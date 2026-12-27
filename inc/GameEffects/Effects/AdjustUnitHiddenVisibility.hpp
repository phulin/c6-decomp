#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitHiddenVisibility final : public GameEffects::Effects::UnitEffect {
    bool m_bHidden;
public:
    // XP2 declaration 0x2358680
    static const char * GetTypeName();
    // XP2 declaration 0x2358690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23586a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358700
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2358730
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
