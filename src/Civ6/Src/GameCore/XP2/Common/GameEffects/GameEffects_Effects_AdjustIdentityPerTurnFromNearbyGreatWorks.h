#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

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
