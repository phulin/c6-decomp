#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BoostSource.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerRandomCivicBoostGoodyHut final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::BoostSource m_eSource;
public:
    // XP2 declaration 0x234fc70
    static const char * GetTypeName();
    // XP2 declaration 0x234fc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234fc90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234fdb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234fdd0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234fde0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
