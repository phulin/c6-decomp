#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerUnitBuildDisabled final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitTypes m_UnitType;
public:
    // XP2 declaration 0x23aec80
    static const char * GetTypeName();
    // XP2 declaration 0x23aec90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aecd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aed40
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23aed70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
