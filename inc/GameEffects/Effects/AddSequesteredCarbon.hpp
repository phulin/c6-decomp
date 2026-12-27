#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddSequesteredCarbon final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23ccbd0
    static const char * GetTypeName();
    // XP2 declaration 0x23ccbe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ccbf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ccc70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cccb0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
