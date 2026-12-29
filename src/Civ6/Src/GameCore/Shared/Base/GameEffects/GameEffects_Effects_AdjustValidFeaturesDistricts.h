#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustValidFeaturesDistricts final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    GameCore::FeatureTypes m_Feature;
public:
    // XP2 declaration 0x235c260
    static const char * GetTypeName();
    // XP2 declaration 0x235c270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235c280
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235c330
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235c350
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
