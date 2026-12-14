#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyTradeRelations : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23acfa0
    static const char * GetTypeName();
    // XP2 declaration 0x23acfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436bb0
    virtual ~DiplomacyTradeRelations();
protected:
    // XP2 declaration 0x2436bd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    unsigned int m_TradeBonus;  // 0x78
    unsigned int m_noTradePenalty;  // 0x7c
    bool m_applyBonusPerTradeRoute;  // 0x80
    bool m_onlyExamineInboundTrade;  // 0x81
};

} // namespace xp2::GameEffects::Effects
