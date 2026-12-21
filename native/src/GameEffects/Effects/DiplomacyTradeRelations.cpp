#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyTradeRelations.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ad390
bool GameEffects::Effects::DiplomacyTradeRelations::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23acfa0
const char * DiplomacyTradeRelations::GetTypeName() { return "EFFECT_DIPLOMACY_TRADE_RELATIONS"; }

// Linux XP2 RVA 0x23acfb0
void DiplomacyTradeRelations::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436bd0
const char * DiplomacyTradeRelations::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRADE_RELATIONS";
}

// Linux XP2 RVA 0x23acfc0
bool DiplomacyTradeRelations::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TradeBonus = args.GetNumericValue("TradeBonus", 2).AsInt();
    m_noTradePenalty = args.GetNumericValue("NoTradePenalty", 0).AsInt();
    m_applyBonusPerTradeRoute = args.GetBooleanValue("BonusPerRoute", false);
    m_onlyExamineInboundTrade = args.GetBooleanValue("OnlyInboundTrade", false);
    return true;
}

} // namespace GameEffects::Effects
