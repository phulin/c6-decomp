#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustSpyOffensiveOperationTime final : public GameEffects::Effects::UnitEffect {
    int m_iReductionPercent;
public:
    // XP2 declaration 0x23a8720
    static const char * GetTypeName();
    // XP2 declaration 0x23a8730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a8740
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a87c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a8850
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
