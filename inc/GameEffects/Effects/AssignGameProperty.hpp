#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GameEffect.hpp"
#include "GameEffects/GameReference.hpp"

namespace GameEffects::Effects {

class AssignGameProperty final : public GameEffects::Effects::GameEffect {
    uint32_t m_Key;
    std::string m_Value;
    std::string m_RemoveValue;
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
};

} // namespace GameEffects::Effects
