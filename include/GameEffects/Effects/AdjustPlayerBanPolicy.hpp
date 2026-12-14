#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanPolicy : public GameEffects::Effects::PlayerEffect {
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
    // XP2 declaration 0x2437ca0
    virtual ~AdjustPlayerBanPolicy();
    // XP2 declaration 0x25fb990
    static void Construct();
private:
    GameCore::PolicyTypes m_ePolicy;  // 0x8
};

} // namespace GameEffects::Effects
