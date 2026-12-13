#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameClimateManager1
namespace GameCore::Interfaces {
class IGameClimateManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c87af0
    IGameClimateManager1();
private:
    using PlotIndexVector = eastl::vector<int, eastl::allocator>;
public:
    // XP2 declaration 0x2c86b60
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetClimateChangeForLastSeaLevelEvent() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetSeverityForLastSeaLevelEvent() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetTilesFlooded() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetTilesSubmerged() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetTotalForestedTiles() const = 0;  // virtual slot 6
    // No separate body
    virtual int GetTurnFirstResourceConsumed() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetCumulativeDeforestationPoints() const = 0;  // virtual slot 8
    // No separate body
    virtual int GetCO2FootprintModifier() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::DeforestationTypes GetDeforestationType() const = 0;  // virtual slot 10
    // No separate body
    virtual int GetNextIceLossTurns() const = 0;  // virtual slot 11
    // No separate body
    virtual int GetNextSeaLevelRiseTurns() const = 0;  // virtual slot 12
    // No separate body
    virtual float GetTemperatureChange() const = 0;  // virtual slot 13
    // No separate body
    virtual GameCore::FixedPoint GetCurrentAverageTemperature() const = 0;  // virtual slot 14
    // No separate body
    virtual int GetTotalCO2Footprint() const = 0;  // virtual slot 15
    // No separate body
    virtual int GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const = 0;  // virtual slot 16
    // No separate body
    virtual int GetPlayerThisTurnCO2(GameCore::PlayerTypes) const = 0;  // virtual slot 17
    // No separate body
    virtual int GetPlayerLastTurnCO2(GameCore::PlayerTypes) const = 0;  // virtual slot 18
    // No separate body
    virtual int GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const = 0;  // virtual slot 19
    // No separate body
    virtual int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const = 0;  // virtual slot 20
    // No separate body
    virtual int GetPlayerCarbonSequestered(GameCore::PlayerTypes) const = 0;  // virtual slot 21
    // No separate body
    virtual int GetNumStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;  // virtual slot 22
    // No separate body
    virtual int GetNumStorms() const = 0;  // virtual slot 23
    // No separate body
    virtual int GetNumActiveStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;  // virtual slot 24
    // No separate body
    virtual int GetNumActiveStorms() const = 0;  // virtual slot 25
    // No separate body
    virtual GameCore::RandomEventTypes GetActiveStormTypeAtPlot(int) const = 0;  // virtual slot 26
    // No separate body
    virtual GameCore::StormID GetActiveStormAtPlot(int) const = 0;  // virtual slot 27
    // No separate body
    virtual bool HaveActiveStorm() const = 0;  // virtual slot 28
    // No separate body
    virtual GameCore::StormID GetFirstActiveStorm() const = 0;  // virtual slot 29
    // No separate body
    virtual GameCore::StormID GetNextActiveStorm(const GameCore::StormID) const = 0;  // virtual slot 30
    // No separate body
    virtual uint GetStormPlots(const GameCore::StormID, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector &) const = 0;  // virtual slot 31
    // No separate body
    virtual int GetPreviousStormDistanceFromPlot(int) const = 0;  // virtual slot 32
    // No separate body
    virtual bool IsStormRevealed(const GameCore::StormID, GameCore::PlayerTypes) const = 0;  // virtual slot 33
    // No separate body
    virtual bool GetStormDataByID(const GameCore::StormID, GameCore::Interfaces::StormData1 *) const = 0;  // virtual slot 34
    // No separate body
    virtual int GetNumDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;  // virtual slot 35
    // No separate body
    virtual int GetNumDroughts() const = 0;  // virtual slot 36
    // No separate body
    virtual int GetNumActiveDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const = 0;  // virtual slot 37
    // No separate body
    virtual int GetNumActiveDroughts() const = 0;  // virtual slot 38
    // No separate body
    virtual GameCore::RandomEventTypes GetActiveDroughtTypeAtPlot(int) const = 0;  // virtual slot 39
    // No separate body
    virtual uint GetDroughtPlots(const GameCore::DroughtID, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector &) const = 0;  // virtual slot 40
    // No separate body
    virtual int GetClimateChangeLevel() const = 0;  // virtual slot 41
    // No separate body
    virtual int GetClimateChangeFromRealism() const = 0;  // virtual slot 42
    // No separate body
    virtual int GetClimateChangeFromTemperature() const = 0;  // virtual slot 43
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Interfaces::StormData1
namespace GameCore::Interfaces {
struct StormData1 {
public:
    GameCore::RandomEventTypes m_eStormType;  // offset 0x0
    GameCore::DirectionTypes m_eCurrentDirection;  // offset 0x4
};
}
#endif // XP2 scaffold
