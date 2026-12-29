#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityTourismLateEras final : public GameEffects::Effects::CityEffect {
    GameCore::EraTypes m_eMinEra;
    int m_iModifier;
public:
    // XP2 declaration 0x2347f10
    static const char * GetTypeName();
    // XP2 declaration 0x2347f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2347f30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2347ff0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2348010
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
