#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerScienceVP final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_xAmount;
public:
    // XP2 declaration 0x23d4b30
    static const char * GetTypeName();
    // XP2 declaration 0x23d4b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4b50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4be0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4c20
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
