#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard
namespace GameEffects::Effects {
class DiplomacyAgendaPerpetuallyOnGuard : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433f50
    virtual ~DiplomacyAgendaPerpetuallyOnGuard();  // virtual slot 0
    // XP2 declaration 0x24da200
    DiplomacyAgendaPerpetuallyOnGuard();
    // XP2 declaration 0x23646e0
    static const char * GetTypeName();
    // XP2 declaration 0x23646f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2364790
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2364900
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2364910
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2364920
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433f70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2364700
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_PenaltyPerOccupiedCity;  // offset 0x78
};
}
#endif // XP2 scaffold
