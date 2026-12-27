#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerScienceVPPerTurn final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_xAmount;
public:
    // XP2 declaration 0x23d4c60
    static const char * GetTypeName();
    // XP2 declaration 0x23d4c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4c80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4d10
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4d50
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
