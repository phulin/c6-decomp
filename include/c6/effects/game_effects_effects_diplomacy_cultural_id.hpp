#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyCulturalId
namespace GameEffects::Effects {
class DiplomacyCulturalId : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2436a70
    virtual ~DiplomacyCulturalId();  // virtual slot 0
    // XP2 declaration 0x259baf0
    DiplomacyCulturalId();
    // XP2 declaration 0x23abc70
    static const char * GetTypeName();
    // XP2 declaration 0x23abc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23abc90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23abd10
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23abd20
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23abd30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2436a90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23abd80
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_netCityGainUpperBound;  // offset 0x78
    int m_netCityGainLowerBound;  // offset 0x7c
    int m_netCityGainMultiplier;  // offset 0x80
};
}
#endif // XP2 scaffold
