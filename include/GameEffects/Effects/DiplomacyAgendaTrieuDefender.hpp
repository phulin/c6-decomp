#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433fb0 0x24dada0
class DiplomacyAgendaTrieuDefender : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2364e60
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
protected:
    // XP2 declaration 0x2364fd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2365000
    int CalculateScore(GameCore::PlayerTypes otherPlayer) const;
public:
    // XP2 declaration 0x2365010
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23650d0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    bool SupportsRemove() const override;
    // XP2 declaration 0x23650f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
private:
    int m_maxBonus;  // 0x78
    int m_maxPenalty;  // 0x7c
    int m_incrementPeace;  // 0x80
    int m_incrementWar;  // 0x84
};

} // namespace GameEffects::Effects
