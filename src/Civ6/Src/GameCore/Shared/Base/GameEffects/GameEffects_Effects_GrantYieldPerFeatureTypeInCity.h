#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantYieldPerFeatureTypeInCity final : public GameEffects::Effects::CityEffect {
    GameCore::FeatureTypes m_Feature;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x236f080
    static const char * GetTypeName();
    // XP2 declaration 0x236f090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f0a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236f190
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236f2c0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236f2d0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
