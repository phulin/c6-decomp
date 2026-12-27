#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustIdentityPerTurnFromNearbyGreatWorks final : public GameEffects::Effects::PlayerEffect {
    bool m_DomesticCities;
    bool m_ForeignCities;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x23d16f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1710
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d17f0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d1870
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
