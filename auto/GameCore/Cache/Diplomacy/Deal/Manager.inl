#pragma once
#include "GameCore/Cache/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
namespace GameCore::Cache::Diplomacy::Deal {
inline GameCore::Cache::Diplomacy::Deal::Instance * Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    return GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer);
}
}
namespace GameCore::Cache::Diplomacy::Deal {
inline void Manager::CopyIncomingToOutgoingWorkingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    GameCore::Diplomacy::Deal::Manager::CopyIncomingToOutgoingWorkingDeal(eThisPlayer, eOtherPlayer);
}
}
namespace GameCore::Cache::Diplomacy::Deal {
inline GameCore::Diplomacy::Deal::ValidationResult Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction, GameCore::Diplomacy::Deal::ResultsType * pkResults) {
    return GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(eAction, eThisPlayer, eOtherPlayer, eRespondingToAction, pkResults);
}
}
namespace GameCore::Cache::Diplomacy::Deal {
inline void Manager::ClearWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    GameCore::Diplomacy::Deal::Manager::ClearWorkingDeal(eDirection, eThisPlayer, eOtherPlayer);
}
}
