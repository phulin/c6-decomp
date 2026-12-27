#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScore final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    int m_iMinScore;
public:
    // XP2 declaration 0x23a5c80
    static const char * GetTypeName();
    // XP2 declaration 0x23a5c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5ca0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5d70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a5dc0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
