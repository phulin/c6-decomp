#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaBullMoose
namespace GameEffects::Effects {
class DiplomacyAgendaBullMoose : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433c20
    virtual ~DiplomacyAgendaBullMoose();  // virtual slot 0
    // XP2 declaration 0x24d3970
    DiplomacyAgendaBullMoose();
    // XP2 declaration 0x235f420
    static const char * GetTypeName();
    // XP2 declaration 0x235f430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235f460
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x235f780
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x235f790
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x235f820
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x235f7a0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x235f440
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
};
}
#endif // XP2 scaffold
