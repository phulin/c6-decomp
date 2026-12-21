#include "GameCore/Player/Influence.hpp"
#include "GameCore/Analysis/Economy.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1420
Economy::Economy() = default;

} // namespace GameCore::Analysis

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1840
int Economy::CountOutgoingTradeRoutes(const GameCore::Player::Instance * player) const {
    return player ? player->GetTrade().CountOutgoingRoutes() : 0;
}

// Linux XP2 RVA 0x21e1880
int Economy::CountEnvoysActive(const GameCore::Player::Instance * player) const {
    return player ? player->GetInfluence().CountTokensGivenToAnyPlayer() : 0;
}

} // namespace GameCore::Analysis
