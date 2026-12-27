#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/CivicTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustFeaturePrereq final : public GameEffects::Effects::PlayerEffect {
    GameCore::CivicTypes m_eCivic;
    GameCore::FeatureTypes m_eFeature;
public:
    // XP2 declaration 0x234c170
    static const char * GetTypeName();
    // XP2 declaration 0x234c180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c190
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c240
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c270
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234c280
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
