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

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Climate {
inline AutoVariableString ResourceConsumed::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_eResource=%i, m_xAmount=%i",
        m_ePlayer, m_eResource, m_xAmount.AsInt());
    return text;
}
}

namespace GameCore::Game::Climate {
inline AutoVariableString CarbonSequestered::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iAmount=%i", m_ePlayer, m_iAmount);
    return text;
}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974d30
inline NotificationData::NotificationData()
    : iPlotLocation(-1), iNotificationCollectionID(~0u), iTilesDamaged(0),
      iPopLost(0), iUnitsLost(0), iFertilityAdded(0) {}

inline Storm::Storm()
    : m_eStormType(GameCore::RandomEventTypes::NO_RANDOM_EVENT),
      m_iStartTurn(0),
      m_bActive(true),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)) {}
}
namespace GameCore::Game::Climate {
inline int Storm::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}
}
namespace GameCore::Game::Climate {
inline Storm & Storm::operator=(const Storm& rhs) {
    m_eStormType = rhs.m_eStormType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_eCurrentDirection = rhs.m_eCurrentDirection;
    m_aTurnEndPlots = rhs.m_aTurnEndPlots;
    m_aPlotsAffected = rhs.m_aPlotsAffected;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline Storm & Storm::operator=(Storm&& rhs) {
    m_eStormType = rhs.m_eStormType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_eCurrentDirection = rhs.m_eCurrentDirection;
    m_aTurnEndPlots = static_cast<Storm&&>(rhs).m_aTurnEndPlots;
    m_aPlotsAffected = static_cast<Storm&&>(rhs).m_aPlotsAffected;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = static_cast<Storm&&>(rhs).m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline Storm::Storm(Storm&&) = default;
}
namespace GameCore::Game::Climate {
inline Storm::Storm(const Storm&) = default;
}
namespace GameCore::Game::Climate {
inline AutoVariableString Storm::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eStormType=%i, m_iStartTurn=%i, m_bActive=%i, m_eSeverity=%i, m_szName=%s",
        m_eStormType, m_iStartTurn, m_bActive, m_eSeverity, m_szName.c_str());
    return text;
}
}

namespace GameCore::Game::Climate {
inline Drought::Drought()
    : m_eDroughtType(GameCore::RandomEventTypes::NO_RANDOM_EVENT),
      m_iStartTurn(0),
      m_bActive(true),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)) {}
}
namespace GameCore::Game::Climate {
inline int Drought::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}
}
namespace GameCore::Game::Climate {
inline int Drought::GetEndTurn() const {
    return m_iEndTurn;
}
}
namespace GameCore::Game::Climate {
inline int Drought::GetCurrentPlot() const {
    return m_iCurrentPlot;
}
}
namespace GameCore::Game::Climate {
inline Drought & Drought::operator=(const Drought& rhs) {
    m_eDroughtType = rhs.m_eDroughtType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iEndTurn = rhs.m_iEndTurn;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_aTurnEndPlots = rhs.m_aTurnEndPlots;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline Drought & Drought::operator=(Drought&& rhs) {
    m_eDroughtType = rhs.m_eDroughtType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iEndTurn = rhs.m_iEndTurn;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_aTurnEndPlots = static_cast<Drought&&>(rhs).m_aTurnEndPlots;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = static_cast<Drought&&>(rhs).m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline Drought::Drought(Drought&&) = default;
}
namespace GameCore::Game::Climate {
inline Drought::Drought(const Drought&) = default;
}
namespace GameCore::Game::Climate {
inline AutoVariableString Drought::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDroughtType=%i, m_iStartTurn=%i, m_bActive=%i, m_eSeverity=%i, m_szName=%s",
        m_eDroughtType, m_iStartTurn, m_bActive, m_eSeverity, m_szName.c_str());
    return text;
}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974030
inline bool Drought::IsActive() const {
    return m_bActive;
}

// Linux XP2 RVA 0x29740e0
inline const GameCore::Game::Climate::PlotIndexVector & OneOff::GetPlots() const {
    return m_vPlots;
}

// Linux XP2 RVA 0x2974dc0
inline GameCore::RandomEventTypes OneOff::GetType() const {
    return m_eEventType;
}

inline OneOff::OneOff()
    : m_eEventType(static_cast<GameCore::RandomEventTypes>(-1)), m_iStartTurn(0), m_vPlots(),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)), m_szName() {}
}
namespace GameCore::Game::Climate {
inline OneOff& OneOff::operator=(const OneOff& rhs) {
    m_eEventType = rhs.m_eEventType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_vPlots = rhs.m_vPlots;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::OneOff & OneOff::operator=(GameCore::Game::Climate::OneOff && rhs) {
    m_eEventType = rhs.m_eEventType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_vPlots = rhs.m_vPlots;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline const char * OneOff::GetName() const {
    return m_szName.c_str();
}
}
namespace GameCore::Game::Climate {
inline OneOff::OneOff(const OneOff&) = default;
}
namespace GameCore::Game::Climate {
inline OneOff::OneOff(OneOff&&) = default;
}
namespace GameCore::Game::Climate {
inline AutoVariableString OneOff::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eEventType=%i, m_iStartTurn=%i, m_eSeverity=%i, m_szName=%s",
        m_eEventType, m_iStartTurn, m_eSeverity, m_szName.c_str());
    return text;
}
}

namespace GameCore::Game::Climate {
inline int ClimateData::GetClimateChangeForLastSeaLevelEvent() const {
    return m_iClimateChangeForLastSeaLevelEvent.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetSeverityForLastSeaLevelEvent() const {
    return m_iSeverityForLastSeaLevelEvent.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_aThisTurnCO2Footprint.get()[static_cast<uint>(ePlayer)];
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_aLastTurnCO2Footprint.get()[static_cast<uint>(ePlayer)];
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetLastTurnWorstCO2() const {
    return m_iLastTurnWorstCO2Footprint.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetLastTurnAverageCO2() const {
    return m_iLastTurnAverageCO2Footprint.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTilesFlooded() const {
    return m_iTilesFlooded.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTilesSubmerged() const {
    return m_iTilesSubmerged.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTotalForestedTiles() const {
    return m_iTotalForestedTiles.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTurnFirstResourceConsumed() const {
    return m_iTurnFirstResourceConsumed.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetCumulativeDeforestationPoints() const {
    return m_iCumulativeDeforestationPoints.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetCO2FootprintModifier() const {
    return m_iCO2FootprintModifier.get();
}
}
namespace GameCore::Game::Climate {
inline GameCore::DeforestationTypes ClimateData::GetDeforestationType() const {
    return m_eDeforestationType.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetNextIceLossTurns() const {
    return m_iNextIceLossTurns.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetNextSeaLevelRiseTurns() const {
    return m_iNextSeaLevelRiseTurns.get();
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::HaltFloodFertility() const {
    return m_bHaltFloodFertility.get();
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::HaltStormFertility() const {
    return m_bHaltStormFertility.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetFertilityRemovalChance() const {
    return m_iFertilityRemovalChance.get();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::CO2ByUsageTypeList & ClimateData::GetCO2ByUsageTypeList() const {
    return m_aCO2ByUsageType.get();
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Game::Climate {
inline bool ClimateData::IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Game::Climate::OneOff * kOneOff = GetOneOffByID(kID);
    return kOneOff && IsOneOffRevealed(*kOneOff, ePlayer);
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetOneOffPlots(kOneOff, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}
}

namespace GameCore::Game::Climate {
inline bool ClimateData::IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const {
    if (!IsDroughtActive(kID)) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetDroughtPlots(kID, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}
}

namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetClimateChangeForLastSeaLevelEvent() const {
    return ClimateData::GetClimateChangeForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetSeverityForLastSeaLevelEvent() const {
    return ClimateData::GetSeverityForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetTilesFlooded() const {
    return ClimateData::GetTilesFlooded();
}
}
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetTilesSubmerged() const {
    return ClimateData::GetTilesSubmerged();
}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730cd0
inline SeaLevelModel::SeaLevelModel() = default;

// Linux XP2 RVA 0x2730ce0
inline AtmosphereModel::AtmosphereModel() = default;

// Linux XP2 RVA 0x2730cf0
inline ResourceModel::ResourceModel() = default;

// Linux XP2 RVA 0x2730d00
inline StormModel::StormModel() = default;

// Linux XP2 RVA 0x2730d10
inline DroughtModel::DroughtModel() = default;

// Linux XP2 RVA 0x2730d20
inline OneOffModel::OneOffModel() = default;

// Linux XP2 RVA 0x2975250
inline ClimateDataModel::ClimateDataModel(FAutoArchive &) {}

inline float AtmosphereModel::GetTemperatureChange() const { return ClimateData::GetTemperatureChange(); }
}
namespace GameCore::Game::Climate {
inline bool AtmosphereModel::HaltStormFertility() const { return ClimateData::HaltStormFertility(); }
}
namespace GameCore::Game::Climate {
inline bool AtmosphereModel::HaltFloodFertility() const { return ClimateData::HaltFloodFertility(); }
}
namespace GameCore::Game::Climate {
inline GameCore::FixedPoint AtmosphereModel::GetCurrentAverageTemperature() const {
    return ClimateData::GetCurrentAverageTemperature();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetTotalCO2Footprint() const {
    return ClimateData::GetTotalCO2Footprint();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return ClimateData::GetPlayerCO2Footprint(ePlayer, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerThisTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerLastTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetLastTurnWorstCO2() const {
    return ClimateData::GetLastTurnWorstCO2();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetLastTurnAverageCO2() const {
    return ClimateData::GetLastTurnAverageCO2();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetTotalForestedTiles() const {
    return ClimateData::GetTotalForestedTiles();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetTurnFirstResourceConsumed() const {
    return ClimateData::GetTurnFirstResourceConsumed();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetCumulativeDeforestationPoints() const {
    return ClimateData::GetCumulativeDeforestationPoints();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetCO2FootprintModifier() const {
    return ClimateData::GetCO2FootprintModifier();
}
}
namespace GameCore::Game::Climate {
inline GameCore::DeforestationTypes AtmosphereModel::GetDeforestationType() const {
    return ClimateData::GetDeforestationType();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetNextIceLossTurns() const {
    return ClimateData::GetNextIceLossTurns();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetNextSeaLevelRiseTurns() const {
    return ClimateData::GetNextSeaLevelRiseTurns();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetFertilityRemovalChance() const {
    return ClimateData::GetFertilityRemovalChance();
}
}

namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerRawResourceConsumption(ePlayer, eResource, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerResourceCO2Footprint(ePlayer, eResource, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerCarbonSequestered(ePlayer);
}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2a13540
inline const GameCore::Game::Climate::CO2ByUsageTypeList & ResourceModel::GetCO2ByUsageTypeList() const {
    return ClimateData::GetCO2ByUsageTypeList();
}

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

namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::OneOff * OneOffModel::GetOneOffByID(const GameCore::OneOffID kID) const {
    return ClimateData::GetOneOffByID(kID);
}
}
namespace GameCore::Game::Climate {
inline uint OneOffModel::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetOneOffPlots(kOneOff, kPlots);
}
}

namespace GameCore::Game::Climate {
inline int ClimateDataModel::GetClimateChangeFromRealism() const {
    return ClimateData::GetClimateChangeFromRealism();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::ClimateData & ClimateDataModel::GetValues() const { return *this; }
}
namespace GameCore::Game::Climate {
inline int ClimateDataModel::GetClimateChangeLevel() const {
    return ClimateData::GetClimateChangeLevel();
}
}
namespace GameCore::Game::Climate {
inline int ClimateDataModel::GetClimateChangeFromTemperature() const {
    return ClimateData::GetClimateChangeFromTemperature();
}
}

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
namespace GameCore::Game::Climate {
inline ClimateDataHandler::ClimateDataHandler(FAutoArchive & kParentArchive)
    : ClimateData(),
      SeaLevelModel(),
      AtmosphereModel(),
      ResourceModel(),
      StormModel(),
      DroughtModel(),
      OneOffModel(),
      ClimateDataModel(kParentArchive) {}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::ClimateData & ClimateDataHandler::EditValues() { return *this; }
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_iClimateChangeForLastSeaLevelEvent = iLevel;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_iSeverityForLastSeaLevelEvent = iLevel;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::ChangeTilesFlooded(int iDelta) {
    m_iTilesFlooded += iDelta;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::ChangeTilesSubmerged(int iDelta) {
    m_iTilesSubmerged += iDelta;
}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730cc0
inline const GameCore::Game::Climate::ClimateData & Manager::GetValues() const { return m_kValues.GetValues(); }

// Linux XP2 RVA 0x29735b0
inline GameCore::Game::Climate::ClimateData & Manager::EditValues() {
    return m_kValues.EditValues();
}

// Linux XP2 RVA 0x213d1c0
inline const StormModel & Manager::GetStormModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x21d5d20
inline const GameCore::Game::Climate::DroughtModel & Manager::GetDroughtModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2730900
inline const GameCore::Game::Climate::ClimateDataModel & Manager::GetClimateModel() const { return m_kValues; }

inline float Manager::GetTemperatureChange() const {
    return m_kValues.GetTemperatureChange();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::AtmosphereModel & Manager::GetAtmosphereModel() const { return m_kValues; }
}
namespace GameCore::Game::Climate {
inline int Manager::GetClimateChangeLevel() const {
    return m_kValues.GetClimateChangeLevel();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetClimateChangeForLastSeaLevelEvent() const {
    return m_kValues.GetClimateChangeForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetTotalCO2Footprint() const {
    return m_kValues.GetTotalCO2Footprint();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return m_kValues.GetPlayerCO2Footprint(ePlayer, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.GetPlayerThisTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.GetPlayerLastTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetLastTurnAverageCO2() const {
    return m_kValues.GetLastTurnAverageCO2();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetLastTurnWorstCO2() const {
    return m_kValues.GetLastTurnWorstCO2();
}
}
namespace GameCore::Game::Climate {
inline void Manager::ChangeTilesFlooded(int iDelta) {
    m_kValues.ChangeTilesFlooded(iDelta);
}
}
namespace GameCore::Game::Climate {
inline void Manager::ChangeTilesSubmerged(int iDelta) {
    m_kValues.ChangeTilesSubmerged(iDelta);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetCO2FootprintModifier() const {
    return m_kValues.GetCO2FootprintModifier();
}
}

namespace GameCore::Game::Climate {
inline bool Manager::HaltStormFertility() const {
    return m_kValues.HaltStormFertility();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::SeaLevelModel & Manager::GetSeaLevelModel() const { return m_kValues; }
}
namespace GameCore::Game::Climate {
inline int Manager::GetClimateChangeFromRealism() const {
    return m_kValues.GetClimateChangeFromRealism();
}
}
namespace GameCore::Game::Climate {
inline void Manager::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetClimateChangeForLastSeaLevelEvent(iLevel);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetSeverityForLastSeaLevelEvent() const {
    return m_kValues.GetSeverityForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline void Manager::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetSeverityForLastSeaLevelEvent(iLevel);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetFertilityRemovalChance() const {
    return m_kValues.GetFertilityRemovalChance();
}
}
namespace GameCore::Game::Climate {
inline Manager::~Manager() {}
}
namespace GameCore::Game::Climate {
inline bool Manager::IsTerrainValid(GameCore::Game::PossibleEvent & kEvent, GameCore::TerrainTypes eTerrain) const {
    return IsTerrainValid(kEvent.m_eRandomEvent, eTerrain);
}
}
namespace GameCore::Game::Climate {
inline bool Manager::IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const {
    return IsFeatureValid(kEvent.m_eRandomEvent, eFeature);
}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2a13520
inline const ResourceModel & Manager::GetResourceModel() const { return m_kValues; }

} // namespace GameCore::Game::Climate

#include <cstdint>
#include <limits>

namespace GameCore::Game::Climate {

inline int ScaleFootprint(std::int64_t total, int modifier) {
    // XP2 multiplies at 64 bits and clamps only positive overflow after scaling.
    const int percent = static_cast<int>(modifier + 100u);
    const auto product = static_cast<std::int64_t>(static_cast<std::uint64_t>(total) * percent);
    const auto footprint = product / 100;
    constexpr int maximum = std::numeric_limits<int>::max();
    return footprint > maximum ? maximum : static_cast<int>(footprint);
}

} // namespace GameCore::Game::Climate
