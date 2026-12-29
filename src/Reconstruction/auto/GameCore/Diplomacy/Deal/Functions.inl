#pragma once
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Diplomacy::Deal {
inline void Test() {
    const auto localPlayer = Game::GetInstance().GetLocalPlayer();
    const auto otherPlayer = static_cast<PlayerTypes>(1);
    auto* deal = Manager::GetWorkingDeal(Direction::OUTGOING, localPlayer, otherPlayer);
    if (!deal) return;

    deal->ClearItems();
    auto* item = deal->AddItem(Item::Types::GOLD);
    if (item) item->SetAmount(100);
    Manager::SendWorkingDeal(ProposalAction::PROPOSED, localPlayer, otherPlayer,
                             ProposalAction::NONE, nullptr);
}
}
