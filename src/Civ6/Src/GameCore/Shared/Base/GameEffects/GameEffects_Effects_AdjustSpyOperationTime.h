#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustSpyOperationTime final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitOperationTypes m_eOperationType;
    int m_iReductionPercent;
public:
    // XP2 declaration 0x23544c0
    static const char * GetTypeName();
    // XP2 declaration 0x23544d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23544e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23545a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23545c0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
