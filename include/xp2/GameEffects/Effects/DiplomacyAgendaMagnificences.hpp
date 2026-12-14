#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaMagnificences : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2363660
    static const char * GetTypeName();
    // XP2 declaration 0x2363670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2363680
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23636b0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2363780
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2363930
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2363940
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2363950
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433e70
    virtual ~DiplomacyAgendaMagnificences();
    // XP2 declaration 0x24d8ad0
    DiplomacyAgendaMagnificences();
private:
    int m_maxNetValue;  // 0x78
    int m_adjustPerResource;  // 0x7c
};

} // namespace xp2::GameEffects::Effects
