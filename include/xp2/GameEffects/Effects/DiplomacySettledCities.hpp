#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacySettledCities : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2367920
    static const char * GetTypeName();
    // XP2 declaration 0x2367930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367c20
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24341f0
    virtual ~DiplomacySettledCities();
protected:
    // XP2 declaration 0x2434210
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    bool m_IncludeCapital;  // 0x78
    unsigned int m_Penalty;  // 0x7c
    int m_Range;  // 0x80
};

} // namespace xp2::GameEffects::Effects
