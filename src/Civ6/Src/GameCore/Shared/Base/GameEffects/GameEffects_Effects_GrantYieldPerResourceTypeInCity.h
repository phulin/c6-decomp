#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantYieldPerResourceTypeInCity final : public GameEffects::Effects::CityEffect {
    GameCore::ResourceTypes m_Resource;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    bool m_Improved;
public:
    // XP2 declaration 0x236f4c0
    static const char * GetTypeName();
    // XP2 declaration 0x236f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f4e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236f600
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236f670
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236f680
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
