#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantFreeResourceInCity final : public GameEffects::Effects::CityEffect {
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
public:
    // XP2 declaration 0x236ade0
    static const char * GetTypeName();
    // XP2 declaration 0x236adf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ae00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236aec0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236aef0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
