#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x2348630
    static const char * GetTypeName();
    // XP2 declaration 0x2348640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2348650
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2348710
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2348760
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
