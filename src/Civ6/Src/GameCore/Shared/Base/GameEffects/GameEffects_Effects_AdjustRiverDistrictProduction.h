#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustRiverDistrictProduction final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    int m_ProductionModifier;
public:
    // XP2 declaration 0x2353ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2353ee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353f60
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2353f80
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
