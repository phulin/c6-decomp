#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityYieldPerTerrainClassCitiesImprovement final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::ImprovementTypes m_Improvement;
    int m_Amount;
public:
    // XP2 declaration 0x23cf930
    static const char * GetTypeName();
    // XP2 declaration 0x23cf940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf950
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cfa40
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cfa60
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
