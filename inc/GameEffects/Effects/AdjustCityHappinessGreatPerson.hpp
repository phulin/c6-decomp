#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/HappinessTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityHappinessGreatPerson final : public GameEffects::Effects::CityEffect {
    GameCore::HappinessTypes m_eHappiness;
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;
    int m_iAmount;
public:
    // XP2 declaration 0x2346cd0
    static const char * GetTypeName();
    // XP2 declaration 0x2346ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2346cf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2346de0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2346e10
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
