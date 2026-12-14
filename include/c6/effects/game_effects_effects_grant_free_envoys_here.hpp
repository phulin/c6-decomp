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
    // XP2 declaration 0x236a990
    static const char * GetTypeName();
    // XP2 declaration 0x236a9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
