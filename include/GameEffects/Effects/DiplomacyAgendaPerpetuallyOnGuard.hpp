#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433f50 0x24da200
class DiplomacyAgendaPerpetuallyOnGuard : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2364700
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2364790
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364900
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    bool SupportsRemove() const override;
    // XP2 declaration 0x2364920
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433f70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    float m_PenaltyPerOccupiedCity;  // 0x78
};

} // namespace GameEffects::Effects
