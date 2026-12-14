#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyNewWarmonger : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23dc170
    static const char * GetTypeName();
    // XP2 declaration 0x23dc180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc300
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2438a50
    virtual ~DiplomacyNewWarmonger();
protected:
    // XP2 declaration 0x2438a70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    int m_LowerLimit;  // 0x78
    int m_PercentOfGrievances;  // 0x7c
};

} // namespace xp2::GameEffects::Effects
