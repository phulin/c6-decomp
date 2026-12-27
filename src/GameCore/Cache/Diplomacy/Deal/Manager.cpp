#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Cache/Diplomacy/Deal/Manager.hpp"
#include "au/GameCore/Cache/Diplomacy/Deal/Manager.cpp.h"

namespace GameCore::Cache::Diplomacy::Deal {

// Linux XP2 RVA 0x2722920
GameCore::Cache::Diplomacy::Deal::Instance * Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    return GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer);
}

// Linux XP2 RVA 0x2722930
void Manager::CopyIncomingToOutgoingWorkingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    GameCore::Diplomacy::Deal::Manager::CopyIncomingToOutgoingWorkingDeal(eThisPlayer, eOtherPlayer);
}

// Linux XP2 RVA 0x2722940
GameCore::Diplomacy::Deal::ValidationResult Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction, GameCore::Diplomacy::Deal::ResultsType * pkResults) {
    return GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(eAction, eThisPlayer, eOtherPlayer, eRespondingToAction, pkResults);
}

// Linux XP2 RVA 0x2722980
void Manager::ClearWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    GameCore::Diplomacy::Deal::Manager::ClearWorkingDeal(eDirection, eThisPlayer, eOtherPlayer);
}

} // namespace GameCore::Cache::Diplomacy::Deal
