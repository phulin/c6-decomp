#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaAyyubidDynasty
namespace GameEffects::Effects {
class DiplomacyAgendaAyyubidDynasty : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433cb0
    virtual ~DiplomacyAgendaAyyubidDynasty();  // virtual slot 0
    // XP2 declaration 0x24d50c0
    DiplomacyAgendaAyyubidDynasty();
    // XP2 declaration 0x2360750
    static const char * GetTypeName();
    // XP2 declaration 0x2360760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2360890
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2360ab0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2360ac0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2360ad0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433cd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2360770
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x2360a00
    bool HasOurReligiousBuilding(GameCore::PlayerTypes ePlayer, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2360970
    bool AtWarWithOurReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
    int m_HasBuildingBonus;  // offset 0x78
    int m_StartedOtherReligionPenalty;  // offset 0x7c
    int m_FightingOurReligionPenalty;  // offset 0x80
};
}
#endif // XP2 scaffold
