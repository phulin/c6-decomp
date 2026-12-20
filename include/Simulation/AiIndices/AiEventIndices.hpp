#pragma once

namespace GameCore::AI {
enum class AiEvent : int;
}

namespace Simulation {

struct AiEventIndices {
    GameCore::AI::AiEvent AI_EVENT_GAIN_TECH{-1};
    GameCore::AI::AiEvent AI_EVENT_GAIN_CIVIC{-1};
    GameCore::AI::AiEvent AI_EVENT_UNIT_CAPTURED{-1};
    GameCore::AI::AiEvent AI_EVENT_DESIRE_SETTLE{-1};
    GameCore::AI::AiEvent AI_EVENT_MANAGE_GREAT_PERSON{-1};
    GameCore::AI::AiEvent AI_EVENT_MANAGE_SPY{-1};
    GameCore::AI::AiEvent AI_EVENT_MANAGE_ARCHAEOLOGIST{-1};
    GameCore::AI::AiEvent AI_EVENT_NEEDS_RAILROAD{-1};
    GameCore::AI::AiEvent AI_EVENT_RELIGIOUS_CITY_CONVERTED{-1};
    GameCore::AI::AiEvent AI_EVENT_FOUNDED_RELIGION{-1};
};

} // namespace Simulation
