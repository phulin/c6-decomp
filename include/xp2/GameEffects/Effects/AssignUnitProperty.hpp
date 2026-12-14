#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AssignUnitProperty : public GameEffects::Effects::UnitEffect {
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
    // XP2 declaration 0x2433aa0
    // XP2 declaration 0x2433ad0
    virtual ~AssignUnitProperty();
    // XP2 declaration 0x24d0750
    AssignUnitProperty();
private:
    uint32_t m_Key;  // 0x8
    xp2::Type<"std::__1::string"> m_Value;  // 0x10
    xp2::Type<"std::__1::string"> m_RemoveValue;  // 0x28
};

} // namespace xp2::GameEffects::Effects
