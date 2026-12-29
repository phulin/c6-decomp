#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Climate { class Manager; }
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class Manager; }
namespace GameCore::Interfaces { struct StormData1; }
namespace GameCore { class StormID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameClimateManager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameClimateManager : public GameCore::Interfaces::IGameClimateManager1 {
protected:
    const GameCore::Game::Climate::Manager * m_pkInstance;
    const GameCore::Cache::Game::Climate::Manager * m_pkCacheInstance;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c86f00
    GameClimateManager(const GameCore::Game::Climate::Manager * pkInstance);
    // XP2 declaration 0x2c86f40
    GameClimateManager(const GameCore::Cache::Game::Climate::Manager * pkCacheInstance);
    // XP2 declaration 0x2c86f80
    ~GameClimateManager();
    // XP2 declaration 0x2c86f90
    virtual void * QueryInterface(::Types::GUID guidInterface);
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
    virtual uint GetStormPlots(const GameCore::StormID kStorm, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2c87780
    virtual int GetPreviousStormDistanceFromPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c877c0
    virtual bool IsStormRevealed(const GameCore::StormID kStorm, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c879e0
    virtual bool GetStormDataByID(const GameCore::StormID kStorm, GameCore::Interfaces::StormData1 * pStormData) const;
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
    virtual uint GetDroughtPlots(const GameCore::DroughtID kDrought, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2c87a60
    virtual int GetClimateChangeLevel() const;
    // XP2 declaration 0x2c87a90
    virtual int GetClimateChangeFromRealism() const;
    // XP2 declaration 0x2c87ac0
    virtual int GetClimateChangeFromTemperature() const;
protected:
    // XP2 declaration 0x2c86ff0
    virtual void Destroy();
    // XP2 declaration 0x2c87b10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c87b20
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c86ee0
    static void operator delete(void * p);
    // XP2 declaration 0x2c86ef0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int GameClimateManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c87b10
inline unsigned int GameClimateManager::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
