#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyBrokenPledge : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23ac770
    static const char * GetTypeName();
    // XP2 declaration 0x23ac780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac900
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436af0
    virtual ~DiplomacyBrokenPledge();
protected:
    // XP2 declaration 0x2436b10
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_ModifierPerTransgression;  // 0x78
};

} // namespace xp2::GameEffects::Effects
