#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantPlayerFreeResourceExtracted final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
public:
    // XP2 declaration 0x23dcef0
    static const char * GetTypeName();
    // XP2 declaration 0x23dcf00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dcf10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dcfd0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23dd0a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
