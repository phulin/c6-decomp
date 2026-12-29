#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityCorpsArmyProduction final : public GameEffects::Effects::CityEffect {
    int m_amount;
    std::string m_UnitDomain;
public:
    // XP2 declaration 0x23463a0
    static const char * GetTypeName();
    // XP2 declaration 0x23463b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23463c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2346500
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2346600
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
