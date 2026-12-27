#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Game::Climate { struct NotificationData; }

#include "FAutoVariable.hpp"
#include "GameCore/DeforestationTypes.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/Climate/CO2ByUsageTypeList.hpp"
#include "GameCore/Game/Climate/CarbonSequestered.hpp"
#include "GameCore/Game/Climate/CarbonSequesteredList.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/DroughtIDList.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/OneOffIDList.hpp"
#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "GameCore/Game/Climate/ResourceConsumedList.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Game/Climate/StormIDList.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/StormID.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Game::Climate {

class ClimateData {
public:
    FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aResourcesExpended;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aCO2ByUsageType;
    FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aCarbonSequestered;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iClimateChangeForLastSeaLevelEvent;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iSeverityForLastSeaLevelEvent;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iTilesFlooded;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iTilesSubmerged;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iTotalForestedTiles;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iTurnFirstResourceConsumed;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iCumulativeDeforestationPoints;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iCO2FootprintModifier;
    FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData> m_eDeforestationType;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iNextIceLossTurns;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iNextSeaLevelRiseTurns;
    FAutoVariable<bool, GameCore::Game::Climate::ClimateData> m_bHaltFloodFertility;
    FAutoVariable<bool, GameCore::Game::Climate::ClimateData> m_bHaltStormFertility;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iFertilityRemovalChance;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aThisTurnCO2Footprint;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aLastTurnCO2Footprint;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iLastTurnWorstCO2Footprint;
    FAutoVariable<int, GameCore::Game::Climate::ClimateData> m_iLastTurnAverageCO2Footprint;
    FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aStorms;
    GameCore::Game::Climate::StormIDList m_aActiveStorms;
    FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aDroughts;
    GameCore::Game::Climate::DroughtIDList m_aActiveDroughts;
    FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData> m_aOneOffs;
    GameCore::Game::Climate::OneOffIDList m_aActiveOneOffs;
    ::Types::Vector<GameCore::Game::Climate::NotificationData, ::Types::LinearAlloc::Default<1, 0> > m_aTemporaryNotifications;
    // XP2 declaration 0x2967940
    ClimateData() = default;
    // XP2 declaration 0x29686e0
    void Initialize();
    // XP2 declaration 0x2968950
    void InitializeLists();
    // XP2 declaration 0x2968b00
    int GetClimateChangeLevel() const;
    // XP2 declaration 0x2968b20
    int GetClimateChangeFromRealism() const;
    // XP2 declaration 0x2968b60
    int GetClimateChangeFromTemperature() const;
    // XP2 declaration 0x29752f0
    int GetClimateChangeForLastSeaLevelEvent() const;
    // XP2 declaration 0x2975320
    int GetSeverityForLastSeaLevelEvent() const;
    // XP2 declaration 0x2968b90
    float GetTemperatureChange() const;
    // XP2 declaration 0x2968d10
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2968c50
    int GetTotalCO2Footprint() const;
    // XP2 declaration 0x2968e30
    int GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const;
    // XP2 declaration 0x2939650
    int GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939680
    int GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29396b0
    int GetLastTurnWorstCO2() const;
    // XP2 declaration 0x29396d0
    int GetLastTurnAverageCO2() const;
    // XP2 declaration 0x2c87e30
    int GetTilesFlooded() const;
    // XP2 declaration 0x2c87e40
    int GetTilesSubmerged() const;
    // XP2 declaration 0x2974390
    int GetTotalForestedTiles() const;
    // XP2 declaration 0x29752c0
    int GetTurnFirstResourceConsumed() const;
    // XP2 declaration 0x2c87e50
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x2973ee0
    int GetCO2FootprintModifier() const;
    // XP2 declaration 0x2c87e60
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87e70
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87e80
    int GetNextSeaLevelRiseTurns() const;
    // XP2 declaration 0x2dea550
    bool HaltFloodFertility() const;
    // XP2 declaration 0x29753a0
    bool HaltStormFertility() const;
    // XP2 declaration 0x29753c0
    int GetFertilityRemovalChance() const;
    // XP2 declaration 0x2968f90
    int GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2969060
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x29690e0
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2969010
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    const GameCore::Game::Climate::ResourceConsumedList & GetResourceConsumedList() const;
    // XP2 declaration 0x2a13b70
    const GameCore::Game::Climate::CO2ByUsageTypeList & GetCO2ByUsageTypeList() const;
    const GameCore::Game::Climate::CarbonSequesteredList & GetCarbonSequesteredList() const;
    // XP2 declaration 0x2969880
    int GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x29698e0
    int GetNumStorms() const;
    // XP2 declaration 0x29698f0
    int GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x29699a0
    int GetNumActiveStorms() const;
    // XP2 declaration 0x29699b0
    const GameCore::Game::Climate::Storm * GetStormByIndex(int iStormIndex) const;
    // XP2 declaration 0x29699f0
    const GameCore::Game::Climate::Storm * GetActiveStormByIndex(int iStormIndex) const;
    // XP2 declaration 0x2969400
    const GameCore::Game::Climate::Storm * GetStormByID(const GameCore::StormID kID) const;
    // XP2 declaration 0x29692e0
    GameCore::RandomEventTypes GetActiveStormTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2969640
    const GameCore::Game::Climate::Storm * GetActiveStormAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2969760
    GameCore::StormID GetActiveStormIDAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x29691f0
    bool HaveActiveStorm() const;
    // XP2 declaration 0x2969210
    GameCore::StormID GetFirstActiveStorm() const;
    // XP2 declaration 0x2969260
    GameCore::StormID GetNextActiveStorm(const GameCore::StormID kID) const;
    // XP2 declaration 0x2969ad0
    uint GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const;
    // XP2 declaration 0x2969450
    uint GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const;
    // XP2 declaration 0x2969a50
    int GetPreviousStormDistanceFromPlot(int iPlotIndex) const;
    // XP2 declaration 0x2969b20
    bool IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2969be0
    bool IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2969cb0
    bool HasHexSufferedStorm(int iPlotIndex) const;
    // XP2 declaration 0x296a250
    int GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x296a2b0
    int GetNumDroughts() const;
    // XP2 declaration 0x296a2c0
    int GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x296a370
    int GetNumActiveDroughts() const;
    // XP2 declaration 0x296a380
    const GameCore::Game::Climate::Drought * GetDroughtByIndex(int iDroughtIndex) const;
    // XP2 declaration 0x296a3c0
    const GameCore::Game::Climate::Drought * GetActiveDroughtByIndex(int iDroughtIndex) const;
    // XP2 declaration 0x2969f70
    const GameCore::Game::Climate::Drought * GetDroughtByID(const GameCore::DroughtID kID) const;
    // XP2 declaration 0x2969e40
    GameCore::RandomEventTypes GetActiveDroughtTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2969ff0
    const GameCore::Game::Climate::Drought * GetActiveDroughtAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x296a120
    GameCore::DroughtID GetActiveDroughtIDAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2969d50
    bool HaveActiveDrought() const;
    // XP2 declaration 0x2969d70
    GameCore::DroughtID GetFirstActiveDrought() const;
    // XP2 declaration 0x2969dc0
    GameCore::DroughtID GetNextActiveDrought(const GameCore::DroughtID kID) const;
    // XP2 declaration 0x296a4a0
    uint GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const;
    // XP2 declaration 0x2969fc0
    uint GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const;
    // XP2 declaration 0x296a420
    int GetPreviousDroughtDistanceFromPlot(int iPlotIndex) const;
    // XP2 declaration 0x296a530
    bool IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a5f0
    bool IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a6e0
    bool IsDroughtRelatedImprovement(GameCore::RandomEventTypes eEventType, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x296a4f0
    bool IsDroughtActive(const GameCore::DroughtID kID) const;
    // XP2 declaration 0x296a780
    const GameCore::Game::Climate::OneOff * GetOneOffByIndex(int iOneOffIndex) const;
    // XP2 declaration 0x296a7c0
    const GameCore::Game::Climate::OneOff * GetOneOffByID(const GameCore::OneOffID kID) const;
    // XP2 declaration 0x296a810
    uint GetOneOffPlots(const GameCore::OneOffID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x296a860
    uint GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x296a8a0
    bool IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a8f0
    bool IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2967d70
    ClimateData(FAutoArchive & kParentArchive);
};

} // namespace GameCore::Game::Climate
