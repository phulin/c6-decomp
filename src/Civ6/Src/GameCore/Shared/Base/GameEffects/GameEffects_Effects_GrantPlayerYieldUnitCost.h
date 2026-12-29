#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantPlayerYieldUnitCost final : public GameEffects::Effects::UnitEffect {
    GameCore::YieldTypes m_Yield;
    int m_UnitCostPercent;
public:
    // XP2 declaration 0x236c2f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c310
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236c3d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236c530
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
