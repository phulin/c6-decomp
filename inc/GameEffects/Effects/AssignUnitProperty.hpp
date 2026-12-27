#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AssignUnitProperty final : public GameEffects::Effects::UnitEffect {
    uint32_t m_Key;
    std::string m_Value;
    std::string m_RemoveValue;
public:
    // XP2 declaration 0x235df80
    static const char * GetTypeName();
    // XP2 declaration 0x235df90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235dfa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235e1b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235e280
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
