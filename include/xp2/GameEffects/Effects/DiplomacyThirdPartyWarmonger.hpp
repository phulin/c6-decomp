#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyThirdPartyWarmonger : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23dc460
    static const char * GetTypeName();
    // XP2 declaration 0x23dc470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc6c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2438ab0
    virtual ~DiplomacyThirdPartyWarmonger();
protected:
    // XP2 declaration 0x2438ad0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    int m_LowerLimit;  // 0x78
    int m_PercentOfGrievanceDelta;  // 0x7c
};

} // namespace xp2::GameEffects::Effects
