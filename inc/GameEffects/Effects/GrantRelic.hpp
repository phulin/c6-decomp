#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/RelicSource.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantRelic final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::RelicSource m_eRelicSource;
public:
    // XP2 declaration 0x236cf20
    static const char * GetTypeName();
    // XP2 declaration 0x236cf30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236cf60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236d0b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236d150
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236d160
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
