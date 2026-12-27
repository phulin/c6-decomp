#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/HeroClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerDiscoverHero final : public GameEffects::Effects::PlayerEffect {
    GameCore::HeroClassTypes m_eHeroClassType;
    bool m_bRandomHero;
public:
    // XP2 declaration 0x2370580
    static const char * GetTypeName();
    // XP2 declaration 0x2370590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23705e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370680
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23707d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23707e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
