#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Climate {

using CO2ByUsageTypeList = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::Game::Climate

class AutoVariableString;

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Climate {

class ResourceConsumed {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::ResourceTypes m_eResource;
    GameCore::FixedPoint m_xAmount;
    GameCore::FixedPoint m_xLastTurnAmount;
    GameCore::FixedPoint m_xRawAmount;
    GameCore::FixedPoint m_xRawLastTurnAmount;
    // XP2 declaration 0x2974fe0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate { class ResourceConsumed; }

namespace GameCore::Game::Climate {

using ResourceConsumedList = eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>;

} // namespace GameCore::Game::Climate

class AutoVariableString;

namespace GameCore::Game::Climate {

class CarbonSequestered {
public:
    GameCore::PlayerTypes m_ePlayer;
    int m_iAmount;
    // XP2 declaration 0x2975050
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate { class CarbonSequestered; }

namespace GameCore::Game::Climate {

using CarbonSequesteredList = eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>;

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

using PlotIndexVector = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::Game::Climate

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Game::Climate {

struct NotificationData {
    int iPlotLocation;
    uint32 iNotificationCollectionID;
    int iTilesDamaged;
    int iPopLost;
    int iUnitsLost;
    int iFertilityAdded;
    // XP2 declaration 0x2974d30
    NotificationData();
};

} // namespace GameCore::Game::Climate

class AutoVariableString;

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game::Climate {

class Storm {
public:
    GameCore::RandomEventTypes m_eStormType;
    int m_iStartTurn;
    int m_iStartPlot;
    int m_iCurrentPlot;
    GameCore::DirectionTypes m_eCurrentDirection;
    GameCore::Game::Climate::PlotIndexVector m_aTurnEndPlots;
    GameCore::Game::Climate::PlotIndexVector m_aPlotsAffected;
    bool m_bActive;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    ::String::Basic m_szName;
    // XP2 declaration 0x29750b0
    AutoVariableString toString() const;
    // XP2 declaration 0x2973f90
    int GetTurnEndPlot() const;
    // XP2 declaration 0x2734f20
    Storm();
    // XP2 declaration 0x273b300
    Storm(const GameCore::Game::Climate::Storm &);
    // XP2 declaration 0x2734e80
    Storm(GameCore::Game::Climate::Storm &&);
    // XP2 declaration 0x2730510
    GameCore::Game::Climate::Storm & operator=(const GameCore::Game::Climate::Storm & rhs);
    // XP2 declaration 0x2730580
    GameCore::Game::Climate::Storm & operator=(GameCore::Game::Climate::Storm && rhs);
};

} // namespace GameCore::Game::Climate

namespace GameCore { class StormID; }

namespace GameCore::Game::Climate {

using StormIDList = eastl::vector<GameCore::StormID, eastl::allocator>;

} // namespace GameCore::Game::Climate

class AutoVariableString;

namespace GameCore::Game::Climate {

class Drought {
public:
    GameCore::RandomEventTypes m_eDroughtType;
    int m_iStartTurn;
    int m_iStartPlot;
    int m_iEndTurn;
    int m_iCurrentPlot;
    GameCore::Game::Climate::PlotIndexVector m_aTurnEndPlots;
    bool m_bActive;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    ::String::Basic m_szName;
    // XP2 declaration 0x2975140
    AutoVariableString toString() const;
    // XP2 declaration 0x2974040
    int GetTurnEndPlot() const;
    // XP2 declaration 0x27338f0
    Drought();
    // XP2 declaration 0x273b950
    Drought(const GameCore::Game::Climate::Drought &);
    // XP2 declaration 0x2733880
    Drought(GameCore::Game::Climate::Drought &&);
    // XP2 declaration 0x2730720
    GameCore::Game::Climate::Drought & operator=(const GameCore::Game::Climate::Drought & rhs);
    // XP2 declaration 0x2730790
    GameCore::Game::Climate::Drought & operator=(GameCore::Game::Climate::Drought && rhs);
    // XP2 declaration 0x2974030
    bool IsActive() const;
    GameCore::RandomEventTypes GetType() const;
    // XP2 declaration 0x2974c50
    int GetEndTurn() const;
    GameCore::RandomEventSeverityTypes GetSeverity() const;
    // XP2 declaration 0x2974c30
    int GetCurrentPlot() const;
    const GameCore::Game::Climate::PlotIndexVector & GetPlots() const;
    const char * GetName() const;
};

} // namespace GameCore::Game::Climate

namespace GameCore { class DroughtID; }

namespace GameCore::Game::Climate {

using DroughtIDList = eastl::vector<GameCore::DroughtID, eastl::allocator>;

} // namespace GameCore::Game::Climate

class AutoVariableString;

namespace GameCore::Game::Climate {

class OneOff {
public:
    GameCore::RandomEventTypes m_eEventType;
    int m_iStartTurn;
    int m_iStartPlot;
    GameCore::Game::Climate::PlotIndexVector m_vPlots;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    ::String::Basic m_szName;
    // XP2 declaration 0x29751d0
    AutoVariableString toString() const;
    // XP2 declaration 0x27322c0
    OneOff();
    // XP2 declaration 0x273bf50
    OneOff(const GameCore::Game::Climate::OneOff &);
    // XP2 declaration 0x2732250
    OneOff(GameCore::Game::Climate::OneOff &&);
    // XP2 declaration 0x2730a40
    GameCore::Game::Climate::OneOff & operator=(const GameCore::Game::Climate::OneOff & rhs);
    // XP2 declaration 0x2732430
    GameCore::Game::Climate::OneOff & operator=(GameCore::Game::Climate::OneOff && rhs);
    // XP2 declaration 0x2974dc0
    GameCore::RandomEventTypes GetType() const;
    GameCore::RandomEventSeverityTypes GetSeverity() const;
    // XP2 declaration 0x29740e0
    const GameCore::Game::Climate::PlotIndexVector & GetPlots() const;
    // XP2 declaration 0x2974680
    const char * GetName() const;
};

} // namespace GameCore::Game::Climate

namespace GameCore { class OneOffID; }

namespace GameCore::Game::Climate {

using OneOffIDList = eastl::vector<GameCore::OneOffID, eastl::allocator>;

} // namespace GameCore::Game::Climate

class FAutoArchive;
namespace GameCore::Game::Climate { struct NotificationData; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ClimateData();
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

class FAutoArchive;

namespace GameCore::Game::Climate {

class SeaLevelModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x29752e0
    int GetClimateChangeForLastSeaLevelEvent() const;
    // XP2 declaration 0x2975310
    int GetSeverityForLastSeaLevelEvent() const;
    // XP2 declaration 0x2c87b70
    int GetTilesFlooded() const;
    // XP2 declaration 0x2c87b80
    int GetTilesSubmerged() const;
protected:
    // XP2 declaration 0x2730cd0
    SeaLevelModel();
    SeaLevelModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate

class FAutoArchive;

namespace GameCore::Game::Climate {

class AtmosphereModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x29744a0
    float GetTemperatureChange() const;
    // XP2 declaration 0x2c87bc0
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2a13b60
    int GetTotalCO2Footprint() const;
    // XP2 declaration 0x243d090
    int GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const;
    // XP2 declaration 0x2939640
    int GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939670
    int GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29396a0
    int GetLastTurnWorstCO2() const;
    // XP2 declaration 0x29396c0
    int GetLastTurnAverageCO2() const;
    // XP2 declaration 0x2c87be0
    int GetTotalForestedTiles() const;
    // XP2 declaration 0x29743a0
    int GetTurnFirstResourceConsumed() const;
    // XP2 declaration 0x2c87bf0
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x29752d0
    int GetCO2FootprintModifier() const;
    // XP2 declaration 0x2c87c00
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87c10
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87c20
    int GetNextSeaLevelRiseTurns() const;
    // XP2 declaration 0x2dea090
    bool HaltFloodFertility() const;
    // XP2 declaration 0x2975390
    bool HaltStormFertility() const;
    // XP2 declaration 0x29753b0
    int GetFertilityRemovalChance() const;
protected:
    // XP2 declaration 0x2730ce0
    AtmosphereModel();
    AtmosphereModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate

class FAutoArchive;

namespace GameCore::Game::Climate {

class ResourceModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2c87c30
    int GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2cb7330
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87c50
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    const GameCore::Game::Climate::ResourceConsumedList & GetResourceConsumedList() const;
    // XP2 declaration 0x2a13540
    const GameCore::Game::Climate::CO2ByUsageTypeList & GetCO2ByUsageTypeList() const;
    // XP2 declaration 0x2c87c60
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    const GameCore::Game::Climate::CarbonSequesteredList & GetCarbonSequesteredList() const;
protected:
    // XP2 declaration 0x2730cf0
    ResourceModel();
    ResourceModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate

class FAutoArchive;
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore { class StormID; }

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

class FAutoArchive;
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class Drought; }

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

class FAutoArchive;
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore { class OneOffID; }

namespace GameCore::Game::Climate {

class OneOffModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2cb74f0
    const GameCore::Game::Climate::OneOff * GetOneOffByID(const GameCore::OneOffID kID) const;
    uint GetOneOffPlots(const GameCore::OneOffID, GameCore::Game::Climate::PlotIndexVector &) const;
    // XP2 declaration 0x2cb7520
    uint GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
protected:
    // XP2 declaration 0x2730d20
    OneOffModel();
    OneOffModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate

class FAutoArchive;
namespace GameCore::Game::Climate { class ClimateData; }

namespace GameCore::Game::Climate {

class ClimateDataModel : public virtual GameCore::Game::Climate::SeaLevelModel, public virtual GameCore::Game::Climate::AtmosphereModel, public virtual GameCore::Game::Climate::ResourceModel, public virtual GameCore::Game::Climate::StormModel, public virtual GameCore::Game::Climate::DroughtModel, public virtual GameCore::Game::Climate::OneOffModel {
public:
    // XP2 declaration 0x2730d30
    ClimateDataModel() = default;
    // XP2 declaration 0x243d5d0
    int GetClimateChangeLevel() const;
    // XP2 declaration 0x2975300
    int GetClimateChangeFromRealism() const;
    // XP2 declaration 0x2c87e20
    int GetClimateChangeFromTemperature() const;
    // XP2 declaration 0x2730910
    const GameCore::Game::Climate::ClimateData & GetValues() const;
protected:
    // XP2 declaration 0x2975250
    ClimateDataModel(FAutoArchive & kParentArchive);
};

} // namespace GameCore::Game::Climate

class FAutoArchive;
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class ClimateData; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore { class OneOffID; }
namespace GameCore { class StormID; }

namespace GameCore::Game::Climate {

class ClimateDataHandler : public GameCore::Game::Climate::ClimateDataModel {
public:
    // XP2 declaration 0x2974190
    ClimateDataHandler(FAutoArchive & kParentArchive);
    // XP2 declaration 0x2974320
    GameCore::Game::Climate::ClimateData & EditValues();
    // XP2 declaration 0x2975330
    void SetClimateChangeForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x2975360
    void SetSeverityForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x2df3320
    void ChangeTilesFlooded(int iDelta);
    // XP2 declaration 0x2df3350
    void ChangeTilesSubmerged(int iDelta);
    // XP2 declaration 0x296a9a0
    GameCore::Game::Climate::Storm * EditStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa00
    GameCore::Game::Climate::Storm * EditActiveStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa60
    GameCore::Game::Climate::Storm * EditStormByID(const GameCore::StormID kID);
    // XP2 declaration 0x296aad0
    void SetStormInactive(const GameCore::StormID kID);
    // XP2 declaration 0x296ab80
    GameCore::Game::Climate::Drought * EditDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296abe0
    GameCore::Game::Climate::Drought * EditActiveDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296ac40
    GameCore::Game::Climate::Drought * EditDroughtByID(const GameCore::DroughtID kID);
    // XP2 declaration 0x296acb0
    void SetDroughtInactive(const GameCore::DroughtID kID);
    // XP2 declaration 0x296ad60
    GameCore::Game::Climate::OneOff * EditOneOffByID(const GameCore::OneOffID kID);
    // XP2 declaration 0x296add0
    void SetOneOffInactive(const GameCore::OneOffID kID);
};

} // namespace GameCore::Game::Climate

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Climate { class AtmosphereModel; }
namespace GameCore::Game::Climate { class ClimateData; }
namespace GameCore::Game::Climate { class ClimateDataModel; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class DroughtModel; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class ResourceModel; }
namespace GameCore::Game::Climate { class SeaLevelModel; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore::Game::Climate { class StormModel; }
namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

namespace GameCore::Game::Climate { class Manager; }
namespace Serialization {
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Climate::Manager &);
}

namespace GameCore::Game::Climate {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Climate::Manager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_CLIMATE = 1015897953;
    FAutoArchiveClassContainer<GameCore::Game::Climate::Manager> m_syncArchive;
    GameCore::Game::Climate::ClimateDataHandler m_kValues;
public:
    // XP2 declaration 0x296ae80
    static const GameCore::Game::Climate::Manager & Get();
    // XP2 declaration 0x296aea0
    static GameCore::Game::Climate::Manager & Edit();
    // XP2 declaration 0x296aec0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x296af40
    static GameCore::Game::Climate::Manager * CreateComponent();
    // XP2 declaration 0x296afb0
    Manager();
    // XP2 declaration 0x296b090
    // XP2 declaration 0x296b0c0
    virtual ~Manager();
    Manager(const GameCore::Game::Climate::Manager &);
    GameCore::Game::Climate::Manager & operator=(const GameCore::Game::Climate::Manager &);
    // XP2 declaration 0x296b0e0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x296b100
    virtual void Uninitialize();
    // XP2 declaration 0x296b110
    virtual void Reset();
    // XP2 declaration 0x296b120
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x296b470
    virtual void DoTurn();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2730cc0
    const GameCore::Game::Climate::ClimateData & GetValues() const;
    // XP2 declaration 0x2730900
    const GameCore::Game::Climate::ClimateDataModel & GetClimateModel() const;
    // XP2 declaration 0x2c87b40
    const GameCore::Game::Climate::SeaLevelModel & GetSeaLevelModel() const;
    // XP2 declaration 0x2c87b90
    const GameCore::Game::Climate::AtmosphereModel & GetAtmosphereModel() const;
    // XP2 declaration 0x2a13520
    const GameCore::Game::Climate::ResourceModel & GetResourceModel() const;
    // XP2 declaration 0x213d1c0
    const GameCore::Game::Climate::StormModel & GetStormModel() const;
    // XP2 declaration 0x21d5d20
    const GameCore::Game::Climate::DroughtModel & GetDroughtModel() const;
    // XP2 declaration 0x29722a0
    void ContinueEvents();
    // XP2 declaration 0x29724d0
    void SendNotifications();
    // XP2 declaration 0x2430380
    int GetClimateChangeLevel() const;
    // XP2 declaration 0x2974490
    int GetClimateChangeFromRealism() const;
    int GetClimateChangeFromTemperature() const;
    // XP2 declaration 0x2974420
    int GetClimateChangeForLastSeaLevelEvent() const;
    // XP2 declaration 0x2974580
    void SetClimateChangeForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x2974520
    int GetSeverityForLastSeaLevelEvent() const;
    // XP2 declaration 0x2974590
    void SetSeverityForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x29746f0
    float GetTemperatureChange() const;
    // XP2 declaration 0x2a13500
    int GetTotalCO2Footprint() const;
    // XP2 declaration 0x242d2e0
    int GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const;
    // XP2 declaration 0x2939330
    int GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939350
    int GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939390
    int GetLastTurnAverageCO2() const;
    // XP2 declaration 0x2939370
    int GetLastTurnWorstCO2() const;
    int GetTilesFlooded() const;
    // XP2 declaration 0x2df1f60
    void ChangeTilesFlooded(int iDelta);
    int GetTilesSubmerged() const;
    // XP2 declaration 0x2df1f80
    void ChangeTilesSubmerged(int iDelta);
    int GetTotalForestedTiles() const;
    int GetTurnFirstResourceConsumed() const;
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x29743f0
    int GetCO2FootprintModifier() const;
    GameCore::DeforestationTypes GetDeforestationType() const;
    int GetNextIceLossTurns() const;
    int GetNextSeaLevelRiseTurns() const;
    bool HaltFloodFertility() const;
    // XP2 declaration 0x2974ab0
    bool HaltStormFertility() const;
    // XP2 declaration 0x2974b30
    int GetFertilityRemovalChance() const;
    int GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    // XP2 declaration 0x296be00
    void ConsumeResource(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, int iAmount, GameCore::ResourceUsageType eUsageType);
    // XP2 declaration 0x296c310
    void ResetPlayerTurnResourceConsumption(GameCore::PlayerTypes ePlayer);
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes) const;
    // XP2 declaration 0x296c380
    void SequesterCarbon(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x296bc30
    int GetCurrentTurnDeforestationPoints();
    // XP2 declaration 0x296c4c0
    int GetFloodBarrierCostMultiplier(const GameCore::City::Instance * pkCity, int iMultiplierPerTile, int iMultiplierPerSeaLevel) const;
    // XP2 declaration 0x296c600
    void TriggerEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2970890
    int PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, int & iClimateIncreasedWeight) const;
    // XP2 declaration 0x29710f0
    int GetNextStormPlot(GameCore::Game::PossibleEvent & kEvent, int iCurrentLocation, int & iMovesRemaining);
    // XP2 declaration 0x296d9a0
    GameCore::DirectionTypes GetStormDirection(int iCurrentLocation);
    // XP2 declaration 0x296d840
    int ChooseStormStartPlot(GameCore::Game::PossibleEvent & kEvent);
    // XP2 declaration 0x29712e0
    int ScoreStormPlot(GameCore::Game::PossibleEvent & kEvent, const GameCore::Map::Plot::Instance * pkCandidatePlot, int iRequiredTiles, int iSpacing) const;
    // XP2 declaration 0x29712d0
    bool IsTerrainValid(GameCore::Game::PossibleEvent & kEvent, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x296d790
    bool IsTerrainValid(GameCore::RandomEventTypes eEventType, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x29718e0
    bool IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x29718f0
    bool IsFeatureValid(GameCore::RandomEventTypes eEventType, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x296db70
    void ApplyStormEffects(GameCore::Game::Climate::Storm & kStorm, int iTurnStrength, int & iTilesDamaged, int & iPopLost, int & iUnitsLost, int & iFertilityAdded);
    // XP2 declaration 0x296e330
    void SendNotification(const GameCore::Game::Climate::Storm & kStorm, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x29709d0
    int GetScaledWeightForMap(int iInitialWeight) const;
    // XP2 declaration 0x296daf0
    ::String::Basic GetStormName(int iPlotIndex);
    // XP2 declaration 0x2971a50
    GameCore::PlayerTypes GetStormNearestPlayer(int iPlotIndex);
    // XP2 declaration 0x29719e0
    ::String::Basic GetDirectionString(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x296ed60
    int ChooseDroughtStartPlot(GameCore::Game::PossibleEvent & kEvent);
    // XP2 declaration 0x2972030
    int ScoreDroughtPlot(GameCore::Game::PossibleEvent & kEvent, const GameCore::Map::Plot::Instance * pkCandidatePlot, int iRequiredTiles, int iSpacing) const;
    // XP2 declaration 0x296f0e0
    void ApplyDroughtEffects(GameCore::Game::Climate::Drought & kDrought, int & iTilesDamaged, int & iPopLost, int & iUnitsLost, int & iFertilityAdded);
    // XP2 declaration 0x296f010
    GameCore::Game::Climate::PlotIndexVector ComputeDroughtPlots(GameCore::Game::Climate::Drought & kDrought) const;
    // XP2 declaration 0x296ece0
    bool IsValidDroughtTile(GameCore::RandomEventTypes eEventType, const GameCore::Map::Plot::Instance * pkCandidatePlot) const;
    // XP2 declaration 0x296f3c0
    void SendNotification(const GameCore::Game::Climate::Drought & kDrought, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x296eea0
    ::String::Basic GetDroughtName(int iPlotIndex);
    // XP2 declaration 0x296f860
    int ChooseOneOffStartPlot(const GameCore::Game::PossibleEvent & kEvent) const;
    // XP2 declaration 0x2972170
    int ScoreOneOffPlot(const GameCore::Game::PossibleEvent & kEvent, const GameCore::Map::Plot::Instance * pkPlot, int iRequiredTiles, int iSpacing) const;
    // XP2 declaration 0x296f7c0
    bool IsValidOneOffTile(GameCore::RandomEventTypes eEventType, const GameCore::Map::Plot::Instance * pkCandidatePlot) const;
    // XP2 declaration 0x296f9c0
    GameCore::Game::Climate::PlotIndexVector ComputeOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, int iPlotIndex) const;
    // XP2 declaration 0x296faf0
    void ApplyOneOffEffects(const GameCore::Game::Climate::OneOff & kOneOff, int & iTilesDamaged, int & iPopLost, int & iUnitsLost, int & iFertilityAdded);
    // XP2 declaration 0x2970410
    void SendNotification(const GameCore::Game::Climate::OneOff & kOneOff, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x296fae0
    ::String::Basic GetOneOffName(int iPlotIndex);
    // XP2 declaration 0x29713c0
    bool FindRequiredTilesAroundPlot(const GameCore::Map::Plot::Instance * pkPlot, uint iRequiredTiles, std::function<bool (const GameCore::Map::Plot::Instance *)> f_ValidateSingleTile, GameCore::Game::Climate::PlotIndexVector & kFoundTiles) const;
private:
    // XP2 declaration 0x2972300
    void DoActiveOneOffs();
    // XP2 declaration 0x2970a50
    void MoveActiveStorms();
    // XP2 declaration 0x2971c10
    void CheckForEndingDroughts();
    // XP2 declaration 0x29735b0
    GameCore::Game::Climate::ClimateData & EditValues();
    // XP2 declaration 0x2972150
    void InitializeLists();
    // XP2 declaration 0x2967930
    void PostUnserialize();
};

} // namespace GameCore::Game::Climate
