#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AssignCityProperty final : public GameEffects::Effects::CityEffect {
    uint32_t m_Key;
    std::string m_Value;
    std::string m_RemoveValue;
public:
    // XP2 declaration 0x235cfa0
    static const char * GetTypeName();
    // XP2 declaration 0x235cfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235cfc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235d1d0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235d2a0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
