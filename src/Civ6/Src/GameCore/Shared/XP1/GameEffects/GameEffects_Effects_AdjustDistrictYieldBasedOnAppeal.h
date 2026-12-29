#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameEffects::Effects {

class AdjustDistrictYieldBasedOnAppeal final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_iRequiredAppeal;
    int m_iTilesRequired;
    int m_iYieldChange;
    GameCore::LocalizationString m_Description;
public:
    // XP2 declaration 0x23a4c20
    static const char * GetTypeName();
    // XP2 declaration 0x23a4c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4c40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a4e70
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a4f20
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
