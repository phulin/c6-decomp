#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantFreeEnvoysHere final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x236a9b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236a990
    static const char * GetTypeName();
    // XP2 declaration 0x236a9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236aa30
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236ab20
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236ab30
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
