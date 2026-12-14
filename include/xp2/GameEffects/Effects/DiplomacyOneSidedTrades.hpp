#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyOneSidedTrades : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2367710
    static const char * GetTypeName();
    // XP2 declaration 0x2367720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23678d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24341c0
    virtual ~DiplomacyOneSidedTrades();
protected:
    // XP2 declaration 0x24341e0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_TradeValuePerModifierPoint;  // 0x78
};

} // namespace xp2::GameEffects::Effects
