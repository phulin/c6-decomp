#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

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
