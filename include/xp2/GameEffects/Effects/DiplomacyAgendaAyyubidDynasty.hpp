#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaAyyubidDynasty : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2360750
    static const char * GetTypeName();
    // XP2 declaration 0x2360760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2360770
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2360890
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
private:
    // XP2 declaration 0x2360970
    bool AtWarWithOurReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2360a00
    bool HasOurReligiousBuilding(GameCore::PlayerTypes ePlayer, GameCore::BuildingTypes eBuilding);
public:
    // XP2 declaration 0x2360ab0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360ac0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360ad0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433cb0
    virtual ~DiplomacyAgendaAyyubidDynasty();
protected:
    // XP2 declaration 0x2433cd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d50c0
    DiplomacyAgendaAyyubidDynasty();
private:
    int m_HasBuildingBonus;  // 0x78
    int m_StartedOtherReligionPenalty;  // 0x7c
    int m_FightingOurReligionPenalty;  // 0x80
};

} // namespace xp2::GameEffects::Effects
