#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaEnvironment
namespace GameEffects::Effects {
class DiplomacyAgendaEnvironment : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433d70
    virtual ~DiplomacyAgendaEnvironment();  // virtual slot 0
    // XP2 declaration 0x24d6800
    DiplomacyAgendaEnvironment();
    // XP2 declaration 0x2361b00
    static const char * GetTypeName();
    // XP2 declaration 0x2361b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2361eb0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2361ef0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2361f00
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2361f10
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433d90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2361c40
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x2361b20
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
    int m_iPlotFeatureRemovedValue;  // offset 0x78
    int m_iNationalParkConstructedValue;  // offset 0x7c
    int m_iForestPlacedValue;  // offset 0x80
    int m_iMaxDiploMagnitude;  // offset 0x84
    int m_iHighScoreThreshold;  // offset 0x88
    int m_iLowScoreThreshold;  // offset 0x8c
    int m_iScoreAllowancePerEra;  // offset 0x90
};
}
#endif // XP2 scaffold
