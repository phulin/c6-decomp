#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanResource final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_Resource;
public:
    // XP2 declaration 0x23d2b00
    static const char * GetTypeName();
    // XP2 declaration 0x23d2b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2b20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2b90
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2bb0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
