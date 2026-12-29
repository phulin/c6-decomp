#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustBuildingYieldChange final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_Building;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    bool m_bCityStatesOnly;
public:
    // XP2 declaration 0x23a2010
    static const char * GetTypeName();
    // XP2 declaration 0x23a2020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2030
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a2150
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a21c0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
