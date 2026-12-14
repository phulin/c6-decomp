#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyEspionage : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2366bf0
    static const char * GetTypeName();
    // XP2 declaration 0x2366c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366e60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24340d0
    virtual ~DiplomacyEspionage();
protected:
    // XP2 declaration 0x24340f0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerTransgression;  // 0x78
};

} // namespace xp2::GameEffects::Effects
