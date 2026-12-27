#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Diplomacy/Deal/DealArray.hpp"
#include "GameCore/Cache/Diplomacy/Deal/DealRef.hpp"
#include "GameCore/Cache/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Cache/Diplomacy/Deal/ItemArray.hpp"
#include "GameCore/Cache/Diplomacy/Deal/ItemRef.hpp"
#include "GameCore/Diplomacy/Deal/Direction.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Diplomacy/Deal/ResultsType.hpp"
#include "GameCore/Diplomacy/Deal/ValidationResult.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Diplomacy::Deal {

class Manager {
public:
    // XP2 declaration 0x27228f0
    static void Initialize();
    // XP2 declaration 0x2722900
    static void Uninitialize();
    // XP2 declaration 0x2722910
    static const GameCore::Cache::Diplomacy::Deal::DealArray & GetPlayerDeals(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722920
    static GameCore::Cache::Diplomacy::Deal::Instance * GetWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2722930
    static void CopyIncomingToOutgoingWorkingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2722940
    static GameCore::Diplomacy::Deal::ValidationResult SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction, GameCore::Diplomacy::Deal::ResultsType * pkResults);
    // XP2 declaration 0x2722980
    static void ClearWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2722950
    static GameCore::Cache::Diplomacy::Deal::DealRef CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2722960
    static GameCore::Cache::Diplomacy::Deal::ItemRef CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2722970
    static void GetPossibleDealItems(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Cache::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2722990
    static bool ViewPendingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
};

} // namespace GameCore::Cache::Diplomacy::Deal
