#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernmentBonusTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustFlatBonus final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    GameCore::GovernmentBonusTypes m_eBonus;
public:
    // XP2 declaration 0x234c290
    static const char * GetTypeName();
    // XP2 declaration 0x234c2a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c2b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c3a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c3c0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
