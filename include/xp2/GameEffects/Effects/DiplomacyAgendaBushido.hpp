#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaBushido : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23610c0
    static const char * GetTypeName();
    // XP2 declaration 0x23610d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23610e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2361270
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
private:
    // XP2 declaration 0x2361440
    int GetFaithCultureStrength(GameCore::PlayerTypes ePlayer);
public:
    // XP2 declaration 0x23614b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23614c0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23614d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433d10
    virtual ~DiplomacyAgendaBushido();
protected:
    // XP2 declaration 0x2433d30
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d5c60
    DiplomacyAgendaBushido();
private:
    float m_TopMilitaryPercentage;  // 0x78
    float m_TopFaithCulturePercentage;  // 0x7c
    int m_FollowsBushidoBonus;  // 0x80
    int m_IgnoresBushidoPenalty;  // 0x84
};

} // namespace xp2::GameEffects::Effects
