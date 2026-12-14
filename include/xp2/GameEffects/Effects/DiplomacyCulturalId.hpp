#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyCulturalId : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23abc70
    static const char * GetTypeName();
    // XP2 declaration 0x23abc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23abc90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23abd10
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23abd20
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23abd30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
private:
    // XP2 declaration 0x23abd80
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2436a70
    virtual ~DiplomacyCulturalId();
protected:
    // XP2 declaration 0x2436a90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x259baf0
    DiplomacyCulturalId();
private:
    int m_netCityGainUpperBound;  // 0x78
    int m_netCityGainLowerBound;  // 0x7c
    int m_netCityGainMultiplier;  // 0x80
};

} // namespace xp2::GameEffects::Effects
