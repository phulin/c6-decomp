#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustNumUnitsSupported final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_eBuildingType;
    int m_iAmount;
public:
    // XP2 declaration 0x234de10
    static const char * GetTypeName();
    // XP2 declaration 0x234de20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234de30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234df00
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234df60
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
