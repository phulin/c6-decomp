#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitInitiationYield final : public GameEffects::Effects::UnitEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    const GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x2359310
    static const char * GetTypeName();
    // XP2 declaration 0x2359320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359330
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23593f0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359430
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
