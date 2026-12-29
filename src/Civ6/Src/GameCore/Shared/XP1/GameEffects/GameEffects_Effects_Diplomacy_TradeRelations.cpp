#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_Diplomacy_TradeRelations.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>> autoregDiplomacyTradeRelations;
}
