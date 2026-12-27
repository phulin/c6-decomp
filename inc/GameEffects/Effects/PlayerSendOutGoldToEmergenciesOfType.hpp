#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerSendOutGoldToEmergenciesOfType final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_xAmount;
    GameCore::EmergencyTypes m_eEmergency;
public:
    // XP2 declaration 0x23dd6a0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd6b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dd6c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dd780
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23dd8f0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
