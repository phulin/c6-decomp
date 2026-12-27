#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PolicyTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerPolicyFavor final : public GameEffects::Effects::PlayerEffect {
    GameCore::PolicyTypes m_ePolicy;
    int m_iFavor;
public:
    // XP2 declaration 0x23d3fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d3fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3ff0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d40b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d40f0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4130
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
