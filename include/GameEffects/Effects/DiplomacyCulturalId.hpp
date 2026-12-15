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
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x23abd30
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
private:
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
public:
    ~DiplomacyCulturalId() override;
protected:
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
public:
    DiplomacyCulturalId();
private:
    int m_netCityGainUpperBound;  // 0x78
    int m_netCityGainLowerBound;  // 0x7c
    int m_netCityGainMultiplier;  // 0x80
};

} // namespace GameEffects::Effects
