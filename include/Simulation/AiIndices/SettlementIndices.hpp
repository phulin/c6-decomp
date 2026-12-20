#pragma once

namespace GameCore::AI {
enum class CitySiteConditions : int;
enum class CitySettlementPreferences : int;
}

namespace Simulation {

struct SettlementIndices {
    GameCore::AI::CitySiteConditions NEAREST_ENEMY_CITY{-1};
    GameCore::AI::CitySiteConditions NEAREST_FRIENDLY_CITY{-1};
    GameCore::AI::CitySiteConditions NEW_RESOURCES{-1};
    GameCore::AI::CitySiteConditions YIELD_INNER{-1};
    GameCore::AI::CitySiteConditions YIELD_TOTAL{-1};
    GameCore::AI::CitySiteConditions COAST{-1};
    GameCore::AI::CitySiteConditions FRESH_WATER{-1};
    GameCore::AI::CitySiteConditions SPECIFIC_RESOURCE{-1};
    GameCore::AI::CitySiteConditions SPECIFIC_FEATURE{-1};
    GameCore::AI::CitySiteConditions RESOURCE_CLASS{-1};
    GameCore::AI::CitySiteConditions FOREIGN_CONTINENT{-1};
    GameCore::AI::CitySiteConditions CULTURAL_PRESSURE{-1};

    GameCore::AI::CitySettlementPreferences SETTLEMENT_MIN_VALUE_NEEDED{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_ADDITIONAL_VALUE_PER_CITY{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_DECAY_TURNS{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_DECAY_AMOUNT{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_CITY_MINIMUM_VALUE{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_CITY_VALUE_MULTIPLIER{-1};
};

} // namespace Simulation
