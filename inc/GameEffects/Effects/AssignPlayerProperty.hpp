#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AssignPlayerProperty final : public GameEffects::Effects::PlayerEffect {
    uint32_t m_Key;
    std::string m_Value;
    std::string m_RemoveValue;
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
};

} // namespace GameEffects::Effects
