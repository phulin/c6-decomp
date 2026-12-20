#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c73ed0
::Data::TypedVariantManager& Manager::GetParameterManager() { return *::Data::TypedVariantManager::GetDefault(); }

// Linux XP2 RVA 0x2c74700
Instance* Manager::SetWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer, const Instance& kDeal) {
    auto* deal = GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer);
    if (deal) *deal = kDeal;
    return deal;
}

// Linux XP2 RVA 0x2c74460
void Manager::ClearWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) { if (auto* deal = GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer)) deal->ClearItems(); }

// Linux XP2 RVA 0x2c743e0
void Manager::CopyIncomingToOutgoingWorkingDeal(PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    auto* outgoing = GetWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
    auto* incoming = GetWorkingDeal(Direction::INCOMING, eThisPlayer, eOtherPlayer);
    if (outgoing && incoming) *outgoing = *incoming;
}

// Linux XP2 RVA 0x2c74480
bool Manager::AreWorkingDealsEqual(PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    auto* incoming = GetWorkingDeal(Direction::INCOMING, eThisPlayer, eOtherPlayer);
    auto* outgoing = GetWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
    return incoming && outgoing && incoming->IsEquivalent(*outgoing);
}

} // namespace GameCore::Diplomacy::Deal
