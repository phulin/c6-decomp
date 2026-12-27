#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantCityTradingPost final : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369d60
    static const char * GetTypeName();
    // XP2 declaration 0x2369d70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369d80
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2369dc0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2369dd0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
