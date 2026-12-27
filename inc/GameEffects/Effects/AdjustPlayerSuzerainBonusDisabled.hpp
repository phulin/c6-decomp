#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerSuzerainBonusDisabled final : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5110
    static const char * GetTypeName();
    // XP2 declaration 0x23d5120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5130
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d5140
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5160
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5180
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
