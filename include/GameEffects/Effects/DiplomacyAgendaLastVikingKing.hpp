#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433e10 0x24d7f40
class DiplomacyAgendaLastVikingKing : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    bool SupportsRemove() const override;
    // XP2 declaration 0x23631d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    float m_TopMilitaryPercentage;  // 0x78
    float m_EquivalentMilitaryPercentage;  // 0x7c
    unsigned int m_TopMilitaryBonus;  // 0x80
    unsigned int m_BetterMilitaryBonus;  // 0x84
};

} // namespace GameEffects::Effects
