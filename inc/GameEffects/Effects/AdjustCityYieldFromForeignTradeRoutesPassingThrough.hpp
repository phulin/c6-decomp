#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityYieldFromForeignTradeRoutesPassingThrough final : public GameEffects::Effects::CityEffect {
    int m_iAmount;
    GameCore::YieldTypes m_eYield;
public:
    // XP2 declaration 0x2349050
    static const char * GetTypeName();
    // XP2 declaration 0x2349060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349130
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2349180
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
