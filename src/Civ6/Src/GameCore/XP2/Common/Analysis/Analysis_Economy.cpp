#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Economy.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

Economy::Economy() = default;

} // namespace GameCore::Analysis
