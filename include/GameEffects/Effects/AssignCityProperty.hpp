#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AssignCityProperty : public GameEffects::Effects::CityEffect {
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
    // XP2 declaration 0x2433960
    // XP2 declaration 0x2433990
    virtual ~AssignCityProperty();
    // XP2 declaration 0x24cf150
    AssignCityProperty();
private:
    uint32_t m_Key;  // 0x8
    xp2::Type<"std::__1::string"> m_Value;  // 0x10
    xp2::Type<"std::__1::string"> m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
