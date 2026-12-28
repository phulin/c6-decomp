#include "GameCore/Player/Influence.hpp"
#include "GameCore/Analysis/Economy.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "FixedPointT.inl"
#include "au/GameCore/Analysis/Economy.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Analysis {


// Linux XP2 RVA 0x21e15e0
FixedPoint Economy::CalculatePlayerYieldGrossRate(const Player::Instance * player, YieldTypes yieldType) const {
    if (!player) return FixedPoint{0};

    FixedPoint total{0};
    if (yieldType != GameCore::YIELD_FOOD && yieldType != GameCore::YIELD_PRODUCTION) {
        total += player->GetYieldRate(yieldType);
    } else {
        const auto & cities = player->GetCities();
        auto city = cities.begin();
        const auto end = cities.end();
        while (city != end) {
            total += (*city).GetYield(yieldType);
            ++city;
        }
    }
    return total;
}

// Linux XP2 RVA 0x21e1700
FixedPoint Economy::CalculatePlayerYieldNetRate(const Player::Instance * player, YieldTypes yieldType) const {
    if (!player) return FixedPoint{0};

    auto total = CalculatePlayerYieldGrossRate(player, yieldType);
    if (yieldType == GameCore::YIELD_FOOD) {
        const auto & cities = player->GetCities();
        auto city = cities.begin();
        const auto end = cities.end();
        while (city != end) {
            const auto & cityInstance = *city;
            const int population = cityInstance.GetPopulation();
            total -= FixedPoint{Rules::Economic::Get().GetFoodConsumption(population)};
            ++city;
        }
    } else if (yieldType == GameCore::YIELD_GOLD) {
        total -= player->GetTreasury().GetTotalMaintenance();
    }
    return total;
}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1840
int Economy::CountOutgoingTradeRoutes(const GameCore::Player::Instance * player) const {
    if (!player) return 0;
    return player->GetTrade().CountOutgoingRoutes();
}

// Linux XP2 RVA 0x21e1860
int Economy::GetOutgoingTradeRouteCapacity(const GameCore::Player::Instance * player) const {
    if (!player) return 0;
    return player->GetTrade().GetOutgoingRouteCapacity();
}

// Linux XP2 RVA 0x21e1880
int Economy::CountEnvoysActive(const GameCore::Player::Instance * player) const {
    if (!player) return 0;
    return player->GetInfluence().CountTokensGivenToAnyPlayer();
}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {

}

namespace GameCore::Analysis {

Economy::Economy() = default;

} // namespace GameCore::Analysis
