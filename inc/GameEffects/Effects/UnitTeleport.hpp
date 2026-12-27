#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class UnitTeleport final : public GameEffects::Effects::UnitEffect {
    int m_iMinRange;
    int m_iMaxRange;
    bool m_bKeepDomain;
public:
    // XP2 declaration 0x2371ca0
    static const char * GetTypeName();
    // XP2 declaration 0x2371cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2371c70
    UnitTeleport();
    // XP2 declaration 0x2371cc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2371dc0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23720f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
