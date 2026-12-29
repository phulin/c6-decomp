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

class RiverAdjacency final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    GameCore::LocalizationString m_Description;
public:
    // XP2 declaration 0x23aef40
    static const char * GetTypeName();
    // XP2 declaration 0x23aef50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23af010
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23af170
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23af200
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
