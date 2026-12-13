#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaParanoid
namespace GameEffects::Effects {
class DiplomacyAgendaParanoid : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433f20
    virtual ~DiplomacyAgendaParanoid();  // virtual slot 0
    // XP2 declaration 0x24d9c40
    DiplomacyAgendaParanoid();
    // XP2 declaration 0x23641a0
    static const char * GetTypeName();
    // XP2 declaration 0x23641b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2364340
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23645b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23645c0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23645d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433f40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23641c0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_DominantMilitaryPercentage;  // offset 0x78
    uint m_NearbyCityRange;  // offset 0x7c
    uint m_ParanoiaModifier;  // offset 0x80
    uint m_NoThreatModifier;  // offset 0x84
};
}
#endif // XP2 scaffold
