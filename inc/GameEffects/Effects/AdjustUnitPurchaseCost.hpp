#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameEffects::Effects {

class AdjustUnitPurchaseCost final : public GameEffects::Effects::CityEffect {
    ::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> > m_Units;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_Amounts;
public:
    // XP2 declaration 0x235aae0
    static const char * GetTypeName();
    // XP2 declaration 0x235aaf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235ab00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235ac60
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235ad50
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
