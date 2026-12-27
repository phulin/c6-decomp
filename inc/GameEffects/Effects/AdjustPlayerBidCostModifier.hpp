#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBidCostModifier final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d2d00
    static const char * GetTypeName();
    // XP2 declaration 0x23d2d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2d20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2da0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2dd0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2e00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
