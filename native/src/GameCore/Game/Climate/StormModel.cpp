#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/StormID.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974f10
bool StormModel::HaveActiveStorm() const {
    return ClimateData::HaveActiveStorm();
}

// Linux XP2 RVA 0x2a135e0
GameCore::StormID StormModel::GetFirstActiveStorm() const {
    return ClimateData::GetFirstActiveStorm();
}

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

// Linux XP2 RVA 0x2cb74e0
const GameCore::Game::Climate::Storm * StormModel::GetStormByIndex(int iStormIndex) const {
    return ClimateData::GetStormByIndex(iStormIndex);
}

// Linux XP2 RVA 0x2cb7480
const GameCore::Game::Climate::Storm * StormModel::GetActiveStormByIndex(int iStormIndex) const {
    return ClimateData::GetActiveStormByIndex(iStormIndex);
}

// Linux XP2 RVA 0x2974330
const GameCore::Game::Climate::Storm * StormModel::GetStormByID(const GameCore::StormID kID) const {
    return ClimateData::GetStormByID(kID);
}

// Linux XP2 RVA 0x2c87cc0
GameCore::RandomEventTypes StormModel::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormTypeAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x213d1e0
const GameCore::Game::Climate::Storm * StormModel::GetActiveStormAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2c87cd0
GameCore::StormID StormModel::GetActiveStormIDAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormIDAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2a13600
uint StormModel::GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetStormPlots(kID, kPlots);
}

// Linux XP2 RVA 0x2974950
int StormModel::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    return ClimateData::GetPreviousStormDistanceFromPlot(iPlotIndex);
}

// Linux XP2 RVA 0x2c87d40
bool StormModel::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsStormRevealed(kID, ePlayer);
}

// Linux XP2 RVA 0x2974c40
bool StormModel::HasHexSufferedStorm(int iPlotIndex) const {
    return ClimateData::HasHexSufferedStorm(iPlotIndex);
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730d00
StormModel::StormModel() = default;

} // namespace GameCore::Game::Climate
