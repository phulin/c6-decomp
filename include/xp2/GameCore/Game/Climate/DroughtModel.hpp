#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

// Native base: protected virtual GameCore::Game::Climate::ClimateData
class DroughtModel {
protected:
    // XP2 declaration 0x2730d10
    DroughtModel();
public:
    // XP2 declaration 0x2730da0
    ~DroughtModel();
    // XP2 declaration 0x2c87d80
    int GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87da0
    int GetNumDroughts() const;
    // XP2 declaration 0x2c87db0
    int GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87dc0
    int GetNumActiveDroughts() const;
    // XP2 declaration 0x2c87dd0
    unsigned int GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2cb7490
    const GameCore::Game::Climate::Drought * GetActiveDroughtByIndex(int iDroughtIndex) const;
    // XP2 declaration 0x2cb74a0
    unsigned int GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2cb74b0
    const GameCore::Game::Climate::Drought * GetActiveDroughtAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2cb74c0
    GameCore::DroughtID GetActiveDroughtIDAtPlot(int iPlotIndex) const;
};

} // namespace xp2::GameCore::Game::Climate
