#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Effects {

class AdjustPlayerInternationalTradeRouteYieldModifier final : public GameEffects::Effects::PlayerEffect {
    ::Types::Vector<GameCore::YieldTypes, ::Types::LinearAlloc::Default<1, 0> > m_Yields;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_Amounts;
public:
    // XP2 declaration 0x234ecb0
    static const char * GetTypeName();
    // XP2 declaration 0x234ecc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234ecd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ee10
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234eef0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
