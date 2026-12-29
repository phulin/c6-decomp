#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436bd0
inline const char * DiplomacyTradeRelations::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRADE_RELATIONS";
}

} // namespace GameEffects::Effects
