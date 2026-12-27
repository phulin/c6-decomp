#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PolicyTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanPolicy final : public GameEffects::Effects::PlayerEffect {
    GameCore::PolicyTypes m_ePolicy;
public:
    // XP2 declaration 0x23d2a20
    static const char * GetTypeName();
    // XP2 declaration 0x23d2a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2a40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2ab0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2ad0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2af0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
