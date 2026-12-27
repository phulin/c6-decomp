#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGoldDispersal final : public GameEffects::Effects::PlayerEffect {
    GameCore::ImprovementTypes m_improvement;
    int m_amount;
public:
    // XP2 declaration 0x234cd20
    static const char * GetTypeName();
    // XP2 declaration 0x234cd30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cd40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ce00
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234ce50
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
