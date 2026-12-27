#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustFreeTechBoostWonderEra final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234c8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234c8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c8e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c960
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c980
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c9a0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
