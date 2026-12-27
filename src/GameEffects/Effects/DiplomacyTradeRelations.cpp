#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyTradeRelations.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyTradeRelations.cpp.h"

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

// Linux XP2 RVA 0x23ad0f0
bool DiplomacyTradeRelations::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    object->GetID();
    const int outgoing = GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(
        GetOwner()->GetID(), object->GetID());
    const int incoming = GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(
        object->GetID(), GetOwner()->GetID());

    int modifier = 0;
    if (incoming > 0) {
        if (m_applyBonusPerTradeRoute)
            modifier += m_TradeBonus * incoming;
        else
            modifier += m_TradeBonus;
    }
    if (!m_onlyExamineInboundTrade && (m_applyBonusPerTradeRoute || incoming == 0) && outgoing > 0) {
        if (m_applyBonusPerTradeRoute)
            modifier += m_TradeBonus * outgoing;
        else
            modifier += m_TradeBonus;
    }

    const bool hasWaitingTrader = HasTraderWaitingToRenew(object->GetID(), GetOwner()->GetID());
    const int routeCount = GameCore::Trade::Manager::Get().CountOutgoingRoutes(object->GetID());
    const bool inboundTradeProblematic = m_onlyExamineInboundTrade && routeCount > 0 && incoming == 0;
    const bool totalTradeProblematic = !m_onlyExamineInboundTrade && outgoing == 0 && incoming == 0;
    if (!hasWaitingTrader && (inboundTradeProblematic || totalTradeProblematic)) {
        modifier -= m_noTradePenalty;
    }

    SetModifierValue(modifier);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23ad280
bool DiplomacyTradeRelations::HasTraderWaitingToRenew(
    GameCore::PlayerTypes eTraderPlayer, GameCore::PlayerTypes eTradeTarget) const {
    auto & units = GameCore::Context::Globals::EditPlayer(eTraderPlayer).EditUnits();
    for (GameCore::Unit::Instance & trader : units) {
        if (GameCore::Types::GetHash(trader.GetType()) ==
                GameCore::Utilities::MakeHash("UNIT_TRADER") &&
            !trader.GetTrade().IsOnActiveRoute()) {
            const GameCore::Player::CityID destination =
                trader.GetTrade().GetLastDestinationTradeCity();
            if (destination.GetOwner() == eTradeTarget) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23ad380
bool DiplomacyTradeRelations::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyTradeRelations.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>> autoregDiplomacyTradeRelations;
}
