#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerDiscoverHero : public GameEffects::Effects::PlayerEffect {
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
    // XP2 declaration 0x2434c80
    virtual ~PlayerDiscoverHero();
    // XP2 declaration 0x24f8150
    PlayerDiscoverHero();
private:
    GameCore::HeroClassTypes m_eHeroClassType;  // 0x8
    bool m_bRandomHero;  // 0xc
};

} // namespace xp2::GameEffects::Effects
