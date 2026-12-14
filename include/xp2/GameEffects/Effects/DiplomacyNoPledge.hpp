#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyNoPledge : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23acb30
    static const char * GetTypeName();
    // XP2 declaration 0x23acb40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23accc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436b50
    virtual ~DiplomacyNoPledge();
protected:
    // XP2 declaration 0x2436b70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerTransgression;  // 0x78
};

} // namespace xp2::GameEffects::Effects
