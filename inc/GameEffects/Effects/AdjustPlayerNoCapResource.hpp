#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerNoCapResource final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_Resource;
public:
    // XP2 declaration 0x23d3e20
    static const char * GetTypeName();
    // XP2 declaration 0x23d3e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3e40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d3eb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3ed0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
