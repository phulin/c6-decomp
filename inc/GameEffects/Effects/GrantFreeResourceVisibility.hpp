#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantFreeResourceVisibility final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_ResourceType;
public:
    // XP2 declaration 0x236af20
    static const char * GetTypeName();
    // XP2 declaration 0x236af30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236af40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236afb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236afd0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236afe0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
