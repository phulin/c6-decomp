#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustFreeCivicBoostWonderEra final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234c6e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c6f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c700
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c780
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c7a0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c7c0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
