#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantFreeResourceExtracted final : public GameEffects::Effects::CityEffect {
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
public:
    // XP2 declaration 0x23dcb50
    static const char * GetTypeName();
    // XP2 declaration 0x23dcb60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dcb70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dcc30
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23dcd10
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
