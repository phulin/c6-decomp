#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

class DiplomacyConvertCity : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
public:
    using GameEffects::Effects::DiplomacySimpleEffect::Apply;
    using GameEffects::Effects::DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x2366b60
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    ~DiplomacyConvertCity() override;
protected:
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
public:
    DiplomacyConvertCity();
private:
    unsigned int m_ConversionPenalty;  // 0x78
};

} // namespace GameEffects::Effects
