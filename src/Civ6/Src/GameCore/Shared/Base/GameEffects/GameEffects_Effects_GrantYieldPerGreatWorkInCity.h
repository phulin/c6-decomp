#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantYieldPerGreatWorkInCity final : public GameEffects::Effects::CityEffect {
    GameCore::GreatWorkObjectTypes m_GreatWorkObjectType;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x236f2e0
    static const char * GetTypeName();
    // XP2 declaration 0x236f2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f300
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236f430
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236f4a0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236f4b0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
