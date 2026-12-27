#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerGoldInterestPercent final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_Percent;
public:
    // XP2 declaration 0x234ea80
    static const char * GetTypeName();
    // XP2 declaration 0x234ea90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234eaa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234eb30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234eb70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
