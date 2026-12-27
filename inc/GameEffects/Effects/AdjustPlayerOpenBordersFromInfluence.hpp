#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerOpenBordersFromInfluence final : public GameEffects::Effects::PlayerEffect {
    GameCore::PlayerTypes m_OwnerID;
public:
    // XP2 declaration 0x234f5e0
    static const char * GetTypeName();
    // XP2 declaration 0x234f5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f630
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f650
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
