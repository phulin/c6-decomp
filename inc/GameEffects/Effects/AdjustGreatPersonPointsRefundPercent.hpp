#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGreatPersonPointsRefundPercent final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234d460
    static const char * GetTypeName();
    // XP2 declaration 0x234d470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234d480
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d500
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d520
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
