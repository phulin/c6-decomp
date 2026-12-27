#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerSuzerainFavorMultiplier final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d52e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d52f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5300
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d5380
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d53b0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d53e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
