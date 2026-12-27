#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernmentBonusTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustAccumulatingBonus final : public GameEffects::Effects::PlayerEffect {
    int m_iIncrement;
    int m_iInterval;
    GameCore::GovernmentBonusTypes m_eBonus;
public:
    // XP2 declaration 0x23a1510
    static const char * GetTypeName();
    // XP2 declaration 0x23a1520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1530
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1670
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a1680
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
