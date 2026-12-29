#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustImprovementValidTerrain final : public GameEffects::Effects::CityEffect {
    GameCore::TerrainTypes m_TerrainType;
    GameCore::ImprovementTypes m_ImprovementType;
public:
    // XP2 declaration 0x23d1bd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1bf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1ca0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23d1cc0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
