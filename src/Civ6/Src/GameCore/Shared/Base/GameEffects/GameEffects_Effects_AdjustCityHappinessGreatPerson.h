#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityHappinessGreatPerson final : public GameEffects::Effects::CityEffect {
    GameCore::HappinessTypes m_eHappiness;
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;
    int m_iAmount;
public:
    // XP2 declaration 0x2346cd0
    static const char * GetTypeName();
    // XP2 declaration 0x2346ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2346cf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2346de0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2346e10
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
