#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "uint.hpp"

namespace GameEffects::Effects {

class DiplomacyTradeRelations final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_TradeBonus;
    uint m_noTradePenalty;
    bool m_applyBonusPerTradeRoute;
    bool m_onlyExamineInboundTrade;
public:
    // XP2 declaration 0x23acfa0
    static const char * GetTypeName();
    // XP2 declaration 0x23acfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ad0f0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ad380
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ad390
    virtual bool SupportsRemove() const;
protected:
    // XP2 declaration 0x2436bd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23ad280
    bool HasTraderWaitingToRenew(GameCore::PlayerTypes eTraderPlayer, GameCore::PlayerTypes eTradeTarget) const;
    // XP2 declaration 0x23acfc0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects
