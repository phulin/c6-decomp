#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_BeliefEffect.h"

namespace GameEffects::Effects {

class AdjustReligionEnableAutoSpread final : public GameEffects::Effects::BeliefEffect {
    int m_Enable;
public:
    // XP2 declaration 0x2353880
    static const char * GetTypeName();
    // XP2 declaration 0x2353890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23538a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353910
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353970
    virtual bool Remove(GameEffects::BeliefReference object);
};

} // namespace GameEffects::Effects
