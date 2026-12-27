#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class TradeRouteDisable final : public GameEffects::Effects::PlayerEffect {
    bool m_DisableInternationalMajor;
    bool m_DisableInternationalMinor;
    bool m_DisableDomestic;
public:
    // XP2 declaration 0x23dd900
    static const char * GetTypeName();
    // XP2 declaration 0x23dd910
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dd920
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dd9e0
    virtual bool Apply(GameEffects::PlayerReference player);
    // XP2 declaration 0x23dda50
    virtual bool Remove(GameEffects::PlayerReference player);
};

} // namespace GameEffects::Effects
