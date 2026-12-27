#include "GameCore/Diplomacy/Deal/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Diplomacy/Deal/Functions.cpp.h"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c75a60
void Test() {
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

} // namespace GameCore::Diplomacy::Deal
