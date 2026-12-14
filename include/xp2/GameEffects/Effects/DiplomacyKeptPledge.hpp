#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyKeptPledge : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23ac950
    static const char * GetTypeName();
    // XP2 declaration 0x23ac960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acae0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436b20
    virtual ~DiplomacyKeptPledge();
protected:
    // XP2 declaration 0x2436b40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerKeptPledge;  // 0x78
};

} // namespace xp2::GameEffects::Effects
