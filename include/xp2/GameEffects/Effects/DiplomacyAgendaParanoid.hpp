#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaParanoid : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23641a0
    static const char * GetTypeName();
    // XP2 declaration 0x23641b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23641c0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2364340
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23645b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23645c0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23645d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433f20
    virtual ~DiplomacyAgendaParanoid();
protected:
    // XP2 declaration 0x2433f40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24d9c40
    DiplomacyAgendaParanoid();
private:
    float m_DominantMilitaryPercentage;  // 0x78
    unsigned int m_NearbyCityRange;  // 0x7c
    unsigned int m_ParanoiaModifier;  // 0x80
    unsigned int m_NoThreatModifier;  // 0x84
};

} // namespace xp2::GameEffects::Effects
