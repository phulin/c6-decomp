#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class Drought; }

#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Climate {

class DroughtModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2c87d80
    int GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87da0
    int GetNumDroughts() const;
    // XP2 declaration 0x2c87db0
    int GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87dc0
    int GetNumActiveDroughts() const;
    const GameCore::Game::Climate::Drought * GetDroughtByIndex(int) const;
    // XP2 declaration 0x2cb7490
    const GameCore::Game::Climate::Drought * GetActiveDroughtByIndex(int iDroughtIndex) const;
    // XP2 declaration 0x2974360
    const GameCore::Game::Climate::Drought * GetDroughtByID(const GameCore::DroughtID kID) const;
    // XP2 declaration 0x21d5d40
    GameCore::RandomEventTypes GetActiveDroughtTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2cb74b0
    const GameCore::Game::Climate::Drought * GetActiveDroughtAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2cb74c0
    GameCore::DroughtID GetActiveDroughtIDAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2974f00
    bool HaveActiveDrought() const;
    GameCore::DroughtID GetFirstActiveDrought() const;
    GameCore::DroughtID GetNextActiveDrought(const GameCore::DroughtID) const;
    // XP2 declaration 0x2c87dd0
    uint GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2cb74a0
    uint GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2974c20
    int GetPreviousDroughtDistanceFromPlot(int iPlotIndex) const;
    // XP2 declaration 0x2974c10
    bool IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const;
    bool IsDroughtRevealed(const GameCore::DroughtID, GameCore::PlayerTypes) const;
    // XP2 declaration 0x21d5d50
    bool IsDroughtRelatedImprovement(GameCore::RandomEventTypes eEventType, GameCore::ImprovementTypes eImprovement) const;
protected:
    // XP2 declaration 0x2730d10
    DroughtModel();
    DroughtModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate
