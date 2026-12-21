#include "GameCore/Player/Influence.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c978a0
void SendTradeRoute::SubscribeToSignals_Impl() {
    m_OnTradeRouteStartedHandle = Context::Globals::GetGame()->GetSignals().OnTradeRouteStarted.Subscribe(
        Message::Slot(this, &SendTradeRoute::OnTradeRouteStarted));
}

// Linux XP2 RVA 0x2c97a60
void SendTradeRoute::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}

// Linux XP2 RVA 0x2c97a90
void SendTradeRoute::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97ae0
const char * SendTradeRoute::GetTypeName() const {
    return "QUEST_SEND_TRADE_ROUTE";
}

// Linux XP2 RVA 0x2c97af0
void SendTradeRoute::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97b00
void SendTradeRoute::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}


// Linux XP2 RVA 0x2c97820
// Linux XP2 RVA 0x2c97880
SendTradeRoute::~SendTradeRoute() {
    m_OnTradeRouteStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2c97a70
void SendTradeRoute::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::GetPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c97a20
bool SendTradeRoute::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    if (Context::Globals::GetGame()) {
        if (Trade::Manager::Get().CountOutgoingRoutesTo(eActor, eClient) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c97960
void SendTradeRoute::OnTradeRouteStarted(const Player::CityID & origin, const Player::CityID & destination) {
    if (origin.GetOwner() == PlayerTypes::NO_PLAYER || destination.GetOwner() == PlayerTypes::NO_PLAYER) return;
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && origin.GetOwner() == q.m_eActor && destination.GetOwner() == q.m_eClient)
            CompleteQuest(q);
    }
}

} // namespace GameCore::Quests::Logic
