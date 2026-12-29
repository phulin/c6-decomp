#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantFreeGreatPersonClassInCity final : public GameEffects::Effects::CityEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
public:
    // XP2 declaration 0x236ab40
    static const char * GetTypeName();
    // XP2 declaration 0x236ab50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ab60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ac20
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236ac80
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236ac90
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
