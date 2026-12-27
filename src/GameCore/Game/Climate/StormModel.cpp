#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/StormID.hpp"
#include "au/GameCore/Game/Climate/StormModel.cpp.h"

namespace GameCore::Game::Climate {





// Linux XP2 RVA 0x2c87cf0
GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    return ClimateData::GetNextActiveStorm(kID);
}

// Linux XP2 RVA 0x2c87c70
int StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumStorms(eEvent, eSeverity);
}

// Linux XP2 RVA 0x2c87c90
int StormModel::GetNumStorms() const {
    return ClimateData::GetNumStorms();
}

// Linux XP2 RVA 0x2c87ca0
int StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumActiveStorms(eEvent, eSeverity);
}

// Linux XP2 RVA 0x2c87cb0
int StormModel::GetNumActiveStorms() const {
    return ClimateData::GetNumActiveStorms();
}





















} // namespace GameCore::Game::Climate
