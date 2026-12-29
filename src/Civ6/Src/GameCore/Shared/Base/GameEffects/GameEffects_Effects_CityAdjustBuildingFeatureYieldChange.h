#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class CityAdjustBuildingFeatureYieldChange final : public GameEffects::Effects::CityEffect {
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
public:
    // XP2 declaration 0x235e940
    static const char * GetTypeName();
    // XP2 declaration 0x235e950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235e9f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235eae0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235eb10
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
