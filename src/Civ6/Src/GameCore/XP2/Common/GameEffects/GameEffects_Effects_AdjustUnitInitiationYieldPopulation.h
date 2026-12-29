#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitInitiationYieldPopulation final : public GameEffects::Effects::UnitEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23d80f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8110
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d81d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d81f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
