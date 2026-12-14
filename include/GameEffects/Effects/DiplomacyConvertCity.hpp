#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

class DiplomacyConvertCity : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
public:
    using GameEffects::Effects::DiplomacySimpleEffect::Apply;
    using GameEffects::Effects::DiplomacySimpleEffect::Remove;
    bool Apply(int other, int id) override;
    bool Remove(int other, int id) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x2366b60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    ~DiplomacyConvertCity() override;
protected:
    // XP2 declaration 0x24340c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    DiplomacyConvertCity();
private:
    unsigned int m_ConversionPenalty;  // 0x78
};

} // namespace GameEffects::Effects
