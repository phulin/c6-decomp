#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResolutionTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerFavorRefundForSuccessfulResolution final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResolutionTypes m_eResolution;
    int m_iWhichEffect;
    int m_iPercent;
public:
    // XP2 declaration 0x23d3820
    static const char * GetTypeName();
    // XP2 declaration 0x23d3830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3840
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d39c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d39f0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3a20
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
