#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_SendTradeRoute.parts/SendTradeRoute.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Quests/Logic/SendTradeRoute.cpp.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c978a0
void SendTradeRoute::SubscribeToSignals_Impl() {
    m_OnTradeRouteStartedHandle = Context::Globals::GetGame()->GetSignals().OnTradeRouteStarted.Subscribe(
        Message::Slot(this, &SendTradeRoute::OnTradeRouteStarted));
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
