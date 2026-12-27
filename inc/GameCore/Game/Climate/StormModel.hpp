#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore { class StormID; }

#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Climate {

class StormModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2c87c70
    int GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87c90
    int GetNumStorms() const;
    // XP2 declaration 0x2c87ca0
    int GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87cb0
    int GetNumActiveStorms() const;
    // XP2 declaration 0x2cb74e0
    const GameCore::Game::Climate::Storm * GetStormByIndex(int iStormIndex) const;
    // XP2 declaration 0x2cb7480
    const GameCore::Game::Climate::Storm * GetActiveStormByIndex(int iStormIndex) const;
    // XP2 declaration 0x2974330
    const GameCore::Game::Climate::Storm * GetStormByID(const GameCore::StormID kID) const;
    // XP2 declaration 0x2c87cc0
    GameCore::RandomEventTypes GetActiveStormTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x213d1e0
    const GameCore::Game::Climate::Storm * GetActiveStormAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c87cd0
    GameCore::StormID GetActiveStormIDAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2974f10
    bool HaveActiveStorm() const;
    // XP2 declaration 0x2a135e0
    GameCore::StormID GetFirstActiveStorm() const;
    // XP2 declaration 0x2c87cf0
    GameCore::StormID GetNextActiveStorm(const GameCore::StormID kID) const;
    // XP2 declaration 0x2a13600
    uint GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x29749f0
    uint GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2974950
    int GetPreviousStormDistanceFromPlot(int iPlotIndex) const;
    // XP2 declaration 0x2974b60
    bool IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c87d40
    bool IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2974c40
    bool HasHexSufferedStorm(int iPlotIndex) const;
protected:
    // XP2 declaration 0x2730d00
    StormModel();
    StormModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate
