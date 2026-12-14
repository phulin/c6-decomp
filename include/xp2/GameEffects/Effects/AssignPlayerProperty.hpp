#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AssignPlayerProperty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x235db70
    static const char * GetTypeName();
    // XP2 declaration 0x235db80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235db90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235dda0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x235de80
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2433a50
    // XP2 declaration 0x2433a80
    virtual ~AssignPlayerProperty();
    // XP2 declaration 0x24d01d0
    AssignPlayerProperty();
private:
    uint32_t m_Key;  // 0x8
    xp2::Type<"std::__1::string"> m_Value;  // 0x10
    xp2::Type<"std::__1::string"> m_RemoveValue;  // 0x28
};

} // namespace xp2::GameEffects::Effects
