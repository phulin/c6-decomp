#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

class DiplomacyTension : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(int other, int id) override;
    bool Remove(int other, int id) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x23dc410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    ~DiplomacyTension() override;
protected:
    // XP2 declaration 0x2438aa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    DiplomacyTension();
};

} // namespace GameEffects::Effects
