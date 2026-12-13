#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyConvertCity
namespace GameEffects::Effects {
class DiplomacyConvertCity : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x24340a0
    virtual ~DiplomacyConvertCity();  // virtual slot 0
    // XP2 declaration 0x24dcb10
    DiplomacyConvertCity();
    // XP2 declaration 0x23669e0
    static const char * GetTypeName();
    // XP2 declaration 0x23669f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366a90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2366b40
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2366b50
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2366b60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2366a00
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x24340c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    uint m_ConversionPenalty;  // offset 0x78
};
}
#endif // XP2 scaffold
