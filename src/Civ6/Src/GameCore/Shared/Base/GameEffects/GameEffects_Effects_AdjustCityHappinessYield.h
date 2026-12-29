#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityHappinessYield final : public GameEffects::Effects::CityEffect {
    GameCore::HappinessTypes m_eHappiness;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
public:
    // XP2 declaration 0x2346e40
    static const char * GetTypeName();
    // XP2 declaration 0x2346e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2346e60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2346f50
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2346f80
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
