#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AssignGameProperty : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x235d780
    static const char * GetTypeName();
    // XP2 declaration 0x235d790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235d7a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235d9b0
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x235da80
    virtual bool Remove(GameEffects::GameReference object);
    // XP2 declaration 0x2433a00
    // XP2 declaration 0x2433a30
    virtual ~AssignGameProperty();
    // XP2 declaration 0x24cfc50
    static void Construct();
private:
    uint32_t m_Key;  // 0x8
    xp2::Type<"std::__1::string"> m_Value;  // 0x10
    xp2::Type<"std::__1::string"> m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
