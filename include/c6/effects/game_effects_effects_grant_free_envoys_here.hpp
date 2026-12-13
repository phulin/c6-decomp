#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeEnvoysHere
namespace GameEffects::Effects {
class GrantFreeEnvoysHere : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x24344b0
    virtual ~GrantFreeEnvoysHere();  // virtual slot 0
    // XP2 declaration 0x24e5ad0
    GrantFreeEnvoysHere();
    // XP2 declaration 0x236a9b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236a990
    static const char * GetTypeName();
    // XP2 declaration 0x236a9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236aa30
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x236ab20
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
    // XP2 declaration 0x236ab30
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
