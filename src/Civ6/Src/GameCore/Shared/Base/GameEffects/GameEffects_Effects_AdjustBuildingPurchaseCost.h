#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustBuildingPurchaseCost final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_eBuildingType;
    int m_iAmount;
public:
    // XP2 declaration 0x2345400
    static const char * GetTypeName();
    // XP2 declaration 0x2345410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2345420
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23454f0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2345550
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
