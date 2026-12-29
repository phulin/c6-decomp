#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Interfaces {

struct StormData1 {
    GameCore::RandomEventTypes m_eStormType;
    GameCore::DirectionTypes m_eCurrentDirection;
};

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore { class DroughtID; }
namespace GameCore::Interfaces { struct StormData1; }
namespace GameCore { class StormID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IGameClimateManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PlotIndexVector = eastl::vector<int, eastl::allocator>;
    // XP2 declaration 0x2c86b60
    static ::Types::GUID GetInterfaceId();
    virtual int GetClimateChangeForLastSeaLevelEvent() const = 0;
    virtual int GetSeverityForLastSeaLevelEvent() const = 0;
    virtual int GetTilesFlooded() const = 0;
    virtual int GetTilesSubmerged() const = 0;
    virtual int GetTotalForestedTiles() const = 0;
    virtual int GetTurnFirstResourceConsumed() const = 0;
    virtual int GetCumulativeDeforestationPoints() const = 0;
    virtual int GetCO2FootprintModifier() const = 0;
    virtual GameCore::DeforestationTypes GetDeforestationType() const = 0;
    virtual int GetNextIceLossTurns() const = 0;
    virtual int GetNextSeaLevelRiseTurns() const = 0;
    virtual float GetTemperatureChange() const = 0;
    virtual GameCore::FixedPoint GetCurrentAverageTemperature() const = 0;
    virtual int GetTotalCO2Footprint() const = 0;
    virtual int GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const = 0;
    virtual int GetPlayerThisTurnCO2(GameCore::PlayerTypes) const = 0;
    virtual int GetPlayerLastTurnCO2(GameCore::PlayerTypes) const = 0;
    virtual int GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const = 0;
    virtual int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const = 0;
    virtual int GetPlayerCarbonSequestered(GameCore::PlayerTypes) const = 0;
    virtual int GetNumStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;
    virtual int GetNumStorms() const = 0;
    virtual int GetNumActiveStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;
    virtual int GetNumActiveStorms() const = 0;
    virtual GameCore::RandomEventTypes GetActiveStormTypeAtPlot(int) const = 0;
    virtual GameCore::StormID GetActiveStormAtPlot(int) const = 0;
    virtual bool HaveActiveStorm() const = 0;
    virtual GameCore::StormID GetFirstActiveStorm() const = 0;
    virtual GameCore::StormID GetNextActiveStorm(const GameCore::StormID) const = 0;
    virtual uint GetStormPlots(const GameCore::StormID, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector &) const = 0;
    virtual int GetPreviousStormDistanceFromPlot(int) const = 0;
    virtual bool IsStormRevealed(const GameCore::StormID, GameCore::PlayerTypes) const = 0;
    virtual bool GetStormDataByID(const GameCore::StormID, GameCore::Interfaces::StormData1 *) const = 0;
    virtual int GetNumDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;
    virtual int GetNumDroughts() const = 0;
    virtual int GetNumActiveDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;
    virtual int GetNumActiveDroughts() const = 0;
    virtual GameCore::RandomEventTypes GetActiveDroughtTypeAtPlot(int) const = 0;
    virtual uint GetDroughtPlots(const GameCore::DroughtID, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector &) const = 0;
    virtual int GetClimateChangeLevel() const = 0;
    virtual int GetClimateChangeFromRealism() const = 0;
    virtual int GetClimateChangeFromTemperature() const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86b60
inline ::Types::GUID IGameClimateManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x39c4854f, 0x5137, 0x40b5, {0xac, 0xa8, 0x1b, 0xd9, 0xf7, 0xd7, 0xfe, 0x89}};
    return id;
}

} // namespace GameCore::Interfaces
