#pragma once
#include "GameCore/Diplomacy/Deal/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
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
