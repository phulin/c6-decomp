#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityYieldPerMajorTradePartner final : public GameEffects::Effects::CityEffect {
    GameCore::FixedPoint m_Amount;
    GameCore::YieldTypes m_YieldType;
public:
    // XP2 declaration 0x23496b0
    static const char * GetTypeName();
    // XP2 declaration 0x23496c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23496d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349790
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23497e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
