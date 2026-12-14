#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Diplomacy::Deal {

class Manager {
public:
    // XP2 declaration 0x27228f0
    static void Initialize();
    // XP2 declaration 0x2722900
    static void Uninitialize();
    // XP2 declaration 0x2722910
    static const GameCore::Cache::Diplomacy::Deal::DealArray & GetPlayerDeals(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722950
    static GameCore::Cache::Diplomacy::Deal::DealRef CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2722960
    static GameCore::Cache::Diplomacy::Deal::ItemRef CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2722970
    static void GetPossibleDealItems(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Cache::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2722990
    static bool ViewPendingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
};

} // namespace xp2::GameCore::Cache::Diplomacy::Deal
