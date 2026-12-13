#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDiscoverHero
namespace GameEffects::Effects {
class PlayerDiscoverHero : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2434c80
    virtual ~PlayerDiscoverHero();  // virtual slot 0
    // XP2 declaration 0x24f8150
    PlayerDiscoverHero();
    // XP2 declaration 0x2370580
    static const char * GetTypeName();
    // XP2 declaration 0x2370590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23705e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2370680
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23707d0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x23707e0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::HeroClassTypes m_eHeroClassType;  // offset 0x8
    bool m_bRandomHero;  // offset 0xc
};
}
#endif // XP2 scaffold
