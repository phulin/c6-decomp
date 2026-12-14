#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyArchaeology : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2365be0
    static const char * GetTypeName();
    // XP2 declaration 0x2365bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365e40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434020
    virtual ~DiplomacyArchaeology();
protected:
    // XP2 declaration 0x2434040
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerTransgression;  // 0x78
};

} // namespace xp2::GameEffects::Effects
