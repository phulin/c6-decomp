#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustFreeTechBoostFirstTradingPostEachCiv final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234c7d0
    static const char * GetTypeName();
    // XP2 declaration 0x234c7e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c7f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c870
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c890
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c8b0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
