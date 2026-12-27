#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantFreeGreatPersonClassInCity final : public GameEffects::Effects::CityEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
public:
    // XP2 declaration 0x236ab40
    static const char * GetTypeName();
    // XP2 declaration 0x236ab50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ab60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ac20
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236ac80
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236ac90
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
