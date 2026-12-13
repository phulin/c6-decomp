#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaTurtler
namespace GameEffects::Effects {
class DiplomacyAgendaTurtler : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438a20
    virtual ~DiplomacyAgendaTurtler();  // virtual slot 0
    // XP2 declaration 0x261be50
    DiplomacyAgendaTurtler();
    // XP2 declaration 0x23dbff0
    static const char * GetTypeName();
    // XP2 declaration 0x23dc000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc0e0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23dc160
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2438a40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23dc010
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_TopRankingDiploMod;  // offset 0x78
    int m_BottomRankingDiploMod;  // offset 0x7c
};
}
#endif // XP2 scaffold
