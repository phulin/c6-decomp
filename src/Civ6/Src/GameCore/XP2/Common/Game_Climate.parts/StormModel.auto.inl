#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
namespace GameCore::Game::Climate {
inline uint StormModel::GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetStormPlots(kStorm, kPlots);
}
}
namespace GameCore::Game::Climate {
inline bool StormModel::IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsStormRevealed(kStorm, ePlayer);
}
}
namespace GameCore::Game::Climate {
inline bool StormModel::HaveActiveStorm() const {
    return ClimateData::HaveActiveStorm();
}
}
namespace GameCore::Game::Climate {
inline GameCore::StormID StormModel::GetFirstActiveStorm() const {
    return ClimateData::GetFirstActiveStorm();
}
}
namespace GameCore::Game::Climate {
inline int StormModel::GetNumStorms() const {
    return ClimateData::GetNumStorms();
}
}
namespace GameCore::Game::Climate {
inline int StormModel::GetNumActiveStorms() const {
    return ClimateData::GetNumActiveStorms();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Storm * StormModel::GetStormByIndex(int iStormIndex) const {
    return ClimateData::GetStormByIndex(iStormIndex);
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Storm * StormModel::GetActiveStormByIndex(int iStormIndex) const {
    return ClimateData::GetActiveStormByIndex(iStormIndex);
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Storm * StormModel::GetStormByID(const GameCore::StormID kID) const {
    return ClimateData::GetStormByID(kID);
}
}
namespace GameCore::Game::Climate {
inline GameCore::RandomEventTypes StormModel::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormTypeAtPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Storm * StormModel::GetActiveStormAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormAtPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline GameCore::StormID StormModel::GetActiveStormIDAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveStormIDAtPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline uint StormModel::GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetStormPlots(kID, kPlots);
}
}
namespace GameCore::Game::Climate {
inline int StormModel::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    return ClimateData::GetPreviousStormDistanceFromPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline bool StormModel::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsStormRevealed(kID, ePlayer);
}
}
namespace GameCore::Game::Climate {
inline bool StormModel::HasHexSufferedStorm(int iPlotIndex) const {
    return ClimateData::HasHexSufferedStorm(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    return ClimateData::GetNextActiveStorm(kID);
}
}
namespace GameCore::Game::Climate {
inline int StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumStorms(eEvent, eSeverity);
}
}
namespace GameCore::Game::Climate {
inline int StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumActiveStorms(eEvent, eSeverity);
}
}
