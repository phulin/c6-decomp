#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustDistrictAdjacentNaturalWonderProduction final : public GameEffects::Effects::CityEffect {
    GameCore::FeatureTypes m_Feature;
    int m_ProductionModifier;
public:
    // XP2 declaration 0x23cfcc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cfcd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cfce0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cfda0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cfdd0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
