#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustDisablePatronage final : public GameEffects::Effects::PlayerEffect {
    bool m_bDisable;
    GameCore::YieldTypes m_Yield;
public:
    // XP2 declaration 0x23a4810
    static const char * GetTypeName();
    // XP2 declaration 0x23a4820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4830
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a48d0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a48f0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a4920
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
