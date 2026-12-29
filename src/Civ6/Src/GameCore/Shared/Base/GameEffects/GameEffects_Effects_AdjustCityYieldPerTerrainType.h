#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityYieldPerTerrainType final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::TerrainTypes m_Terrain;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x2349840
    static const char * GetTypeName();
    // XP2 declaration 0x2349850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349860
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349950
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2349990
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
