#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanPolicy
namespace GameEffects::Effects {
class AdjustPlayerBanPolicy : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437ca0
    virtual ~AdjustPlayerBanPolicy();  // virtual slot 0
    // XP2 declaration 0x25fb990
    AdjustPlayerBanPolicy();
    // XP2 declaration 0x23d2a20
    static const char * GetTypeName();
    // XP2 declaration 0x23d2a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2a40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d2ab0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23d2ad0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x23d2af0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::PolicyTypes m_ePolicy;  // offset 0x8
};
}
#endif // XP2 scaffold
