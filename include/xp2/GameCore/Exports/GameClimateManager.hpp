#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameClimateManager1.hpp"

namespace xp2::GameCore::Exports {

class GameClimateManager : public GameCore::Interfaces::IGameClimateManager1 {
public:
    // XP2 declaration 0x2c86ee0
    static void operator delete(void * p);
    // XP2 declaration 0x2c86ef0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c86f00
    GameClimateManager(const GameCore::Game::Climate::Manager * pkInstance);
    // XP2 declaration 0x2c86f40
    GameClimateManager(const GameCore::Cache::Game::Climate::Manager * pkCacheInstance);
    // XP2 declaration 0x2c86f80
    ~GameClimateManager();
    // XP2 declaration 0x2c86f90
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c86ff0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c87000
    virtual int GetClimateChangeForLastSeaLevelEvent() const;
    // XP2 declaration 0x2c87030
    virtual int GetSeverityForLastSeaLevelEvent() const;
    // XP2 declaration 0x2c87060
    virtual int GetTilesFlooded() const;
    // XP2 declaration 0x2c87090
    virtual int GetTilesSubmerged() const;
    // XP2 declaration 0x2c870c0
    virtual float GetTemperatureChange() const;
    // XP2 declaration 0x2c870f0
    virtual GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2c87130
    virtual int GetTotalCO2Footprint() const;
    // XP2 declaration 0x2c87160
    virtual int GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const;
    // XP2 declaration 0x2c871b0
    virtual int GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c871f0
    virtual int GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c87230
    virtual int GetTotalForestedTiles() const;
    // XP2 declaration 0x2c87260
    virtual int GetTurnFirstResourceConsumed() const;
    // XP2 declaration 0x2c87290
    virtual int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x2c872c0
    virtual int GetCO2FootprintModifier() const;
    // XP2 declaration 0x2c872f0
    virtual GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87330
    virtual int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87370
    virtual int GetNextSeaLevelRiseTurns() const;
    // XP2 declaration 0x2c873b0
    virtual int GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87400
    virtual int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87450
    virtual int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c87490
    virtual int GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c874e0
    virtual int GetNumStorms() const;
    // XP2 declaration 0x2c87510
    virtual int GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87560
    virtual int GetNumActiveStorms() const;
    // XP2 declaration 0x2c87590
    virtual GameCore::RandomEventTypes GetActiveStormTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c875d0
    virtual GameCore::StormID GetActiveStormAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c87620
    virtual bool HaveActiveStorm() const;
    // XP2 declaration 0x2c87650
    virtual GameCore::StormID GetFirstActiveStorm() const;
    // XP2 declaration 0x2c87690
    virtual GameCore::StormID GetNextActiveStorm(const GameCore::StormID kID) const;
    // XP2 declaration 0x2c87710
    // DWARF: virtual uint GetStormPlots(const GameCore::StormID kStorm, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const;
    virtual unsigned int GetStormPlots(const GameCore::StormID kStorm, xp2::Type<"GameCore::Interfaces::IGameClimateManager1::PlotIndexVector"> & kPlots) const;
    // XP2 declaration 0x2c87780
    virtual int GetPreviousStormDistanceFromPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c877c0
    virtual bool IsStormRevealed(const GameCore::StormID kStorm, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c87830
    virtual int GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87880
    virtual int GetNumDroughts() const;
    // XP2 declaration 0x2c878b0
    virtual int GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87900
    virtual int GetNumActiveDroughts() const;
    // XP2 declaration 0x2c87930
    virtual GameCore::RandomEventTypes GetActiveDroughtTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c87970
    // DWARF: virtual uint GetDroughtPlots(const GameCore::DroughtID kDrought, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const;
    virtual unsigned int GetDroughtPlots(const GameCore::DroughtID kDrought, xp2::Type<"GameCore::Interfaces::IGameClimateManager1::PlotIndexVector"> & kPlots) const;
    // XP2 declaration 0x2c879e0
    virtual bool GetStormDataByID(const GameCore::StormID kStorm, GameCore::Interfaces::StormData1 * pStormData) const;
    // XP2 declaration 0x2c87a60
    virtual int GetClimateChangeLevel() const;
    // XP2 declaration 0x2c87a90
    virtual int GetClimateChangeFromRealism() const;
    // XP2 declaration 0x2c87ac0
    virtual int GetClimateChangeFromTemperature() const;
protected:
    // XP2 declaration 0x2c87b10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c87b20
    unsigned int DecrementReference();
private:
    const GameCore::Game::Climate::Manager * m_pkInstance;  // 0x8
    const GameCore::Cache::Game::Climate::Manager * m_pkCacheInstance;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
