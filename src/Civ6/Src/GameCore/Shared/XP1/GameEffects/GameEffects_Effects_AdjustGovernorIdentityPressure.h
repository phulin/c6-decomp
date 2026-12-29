#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GovernorEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustGovernorIdentityPressure final : public GameEffects::Effects::GovernorEffect {
    int m_Amount;
    bool m_DomesticCities;
    bool m_ForeignCities;
    bool m_OncePerCity;
public:
    // XP2 declaration 0x23a5120
    static const char * GetTypeName();
    // XP2 declaration 0x23a5130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5250
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5350
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23a53b0
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
