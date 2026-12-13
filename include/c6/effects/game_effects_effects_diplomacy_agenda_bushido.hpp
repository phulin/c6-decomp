#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaBushido
namespace GameEffects::Effects {
class DiplomacyAgendaBushido : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433d10
    virtual ~DiplomacyAgendaBushido();  // virtual slot 0
    // XP2 declaration 0x24d5c60
    DiplomacyAgendaBushido();
    // XP2 declaration 0x23610c0
    static const char * GetTypeName();
    // XP2 declaration 0x23610d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2361270
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23614b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23614c0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23614d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433d30
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23610e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x2361440
    int GetFaithCultureStrength(GameCore::PlayerTypes ePlayer);
    float m_TopMilitaryPercentage;  // offset 0x78
    float m_TopFaithCulturePercentage;  // offset 0x7c
    int m_FollowsBushidoBonus;  // offset 0x80
    int m_IgnoresBushidoPenalty;  // offset 0x84
};
}
#endif // XP2 scaffold
