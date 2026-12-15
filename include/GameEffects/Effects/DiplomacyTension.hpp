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
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x23dc410
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    ~DiplomacyTension() override;
protected:
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
public:
    DiplomacyTension();
};

} // namespace GameEffects::Effects
