#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DiplomaticSourceTypes.hpp"
#include "GameCore/DiplomaticVisibilitySources.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddDiploVisibility final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    GameCore::DiplomaticVisibilitySources m_eSource;
    GameCore::DiplomaticSourceTypes m_eSourceType;
public:
    // XP2 declaration 0x2343bc0
    static const char * GetTypeName();
    // XP2 declaration 0x2343bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343be0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2343d10
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2343d50
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2343d60
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
