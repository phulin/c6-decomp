#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustCityProperty final : public GameEffects::Effects::CityEffect {
    uint32_t m_Key;
    int32_t m_Amount;
public:
    // XP2 declaration 0x23476b0
    static const char * GetTypeName();
    // XP2 declaration 0x23476c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23476d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23477c0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2347830
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
