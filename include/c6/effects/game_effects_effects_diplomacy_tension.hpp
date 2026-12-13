#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyTension
namespace GameEffects::Effects {
class DiplomacyTension : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438a80
    virtual ~DiplomacyTension();  // virtual slot 0
    // XP2 declaration 0x261c9e0
    DiplomacyTension();
    // XP2 declaration 0x23dc350
    static const char * GetTypeName();
    // XP2 declaration 0x23dc360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc370
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23dc3f0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23dc400
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23dc410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2438aa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
};
}
#endif // XP2 scaffold
