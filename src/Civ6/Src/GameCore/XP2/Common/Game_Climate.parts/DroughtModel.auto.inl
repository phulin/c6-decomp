#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
namespace GameCore::Game::Climate {
inline bool DroughtModel::IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsDroughtRevealed(kDrought, ePlayer);
}
}
namespace GameCore::Game::Climate {
inline bool DroughtModel::IsDroughtRelatedImprovement(GameCore::RandomEventTypes event, GameCore::ImprovementTypes improvement) const {
    return ClimateData::IsDroughtRelatedImprovement(event, improvement);
}
}
namespace GameCore::Game::Climate {
inline bool DroughtModel::HaveActiveDrought() const {
    return ClimateData::HaveActiveDrought();
}
}
namespace GameCore::Game::Climate {
inline int DroughtModel::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumDroughts(eEvent, eSeverity);
}
}
namespace GameCore::Game::Climate {
inline int DroughtModel::GetNumDroughts() const {
    return ClimateData::GetNumDroughts();
}
}
namespace GameCore::Game::Climate {
inline int DroughtModel::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumActiveDroughts(eEvent, eSeverity);
}
}
namespace GameCore::Game::Climate {
inline int DroughtModel::GetNumActiveDroughts() const {
    return ClimateData::GetNumActiveDroughts();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Drought * DroughtModel::GetActiveDroughtByIndex(int iDroughtIndex) const {
    return ClimateData::GetActiveDroughtByIndex(iDroughtIndex);
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Drought * DroughtModel::GetDroughtByID(const GameCore::DroughtID kID) const {
    return ClimateData::GetDroughtByID(kID);
}
}
namespace GameCore::Game::Climate {
inline GameCore::RandomEventTypes DroughtModel::GetActiveDroughtTypeAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveDroughtTypeAtPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Drought * DroughtModel::GetActiveDroughtAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveDroughtAtPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline GameCore::DroughtID DroughtModel::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    return ClimateData::GetActiveDroughtIDAtPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline int DroughtModel::GetPreviousDroughtDistanceFromPlot(int iPlotIndex) const {
    return ClimateData::GetPreviousDroughtDistanceFromPlot(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline uint DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetDroughtPlots(kID, kPlots);
}
}
namespace GameCore::Game::Climate {
inline uint DroughtModel::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetDroughtPlots(kDrought, kPlots);
}
}
