#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

class DiplomacyCulturalId : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using GameEffects::Effects::DiplomacySimpleEffect::Apply;
    using GameEffects::Effects::DiplomacySimpleEffect::Remove;
    bool Apply(int other, int id) override;
    bool Remove(int other, int id) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x23abd30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
private:
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
public:
    ~DiplomacyCulturalId() override;
protected:
    // XP2 declaration 0x2436a90
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    DiplomacyCulturalId();
private:
    int m_netCityGainUpperBound;  // 0x78
    int m_netCityGainLowerBound;  // 0x7c
    int m_netCityGainMultiplier;  // 0x80
};

} // namespace GameEffects::Effects
