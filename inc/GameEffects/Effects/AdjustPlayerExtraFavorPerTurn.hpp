#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerExtraFavorPerTurn final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d3710
    static const char * GetTypeName();
    // XP2 declaration 0x23d3720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3730
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d37b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d37e0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3810
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
