#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernmentBonusTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustBonusRate final : public GameEffects::Effects::PlayerEffect {
    int m_iBonusRate;
    GameCore::GovernmentBonusTypes m_eBonus;
public:
    // XP2 declaration 0x23a1ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23a1ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1f00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1ff0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a2000
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
