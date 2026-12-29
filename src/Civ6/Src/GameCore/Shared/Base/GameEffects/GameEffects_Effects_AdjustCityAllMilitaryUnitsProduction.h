#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityAllMilitaryUnitsProduction final : public GameEffects::Effects::CityEffect {
    int m_Amount;
    int m_StartEra;
    int m_EndEra;
    GameEffects::ArgumentString m_PromotionClass;
public:
    // XP2 declaration 0x23459d0
    static const char * GetTypeName();
    // XP2 declaration 0x23459e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23459f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2345ba0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2345de0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
