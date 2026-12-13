#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AddBelief
namespace GameEffects::Effects {
class AddBelief : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2430e30
    virtual ~AddBelief();  // virtual slot 0
    // XP2 declaration 0x2468a70
    AddBelief();
    // XP2 declaration 0x23438c0
    static const char * GetTypeName();
    // XP2 declaration 0x23438d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23439a0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23439c0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x23439d0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
