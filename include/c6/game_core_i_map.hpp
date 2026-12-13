#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMap1
namespace GameCore::Interfaces {
class IMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8a780
    IMap1();
    // XP2 declaration 0x2c8a7a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(Types::GUID) = 0;  // virtual slot 2
    // No separate body
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(Types::GUID) const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Interfaces::IPlot1 * EditPlot(uint) = 0;  // virtual slot 4
    // No separate body
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(uint) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Interfaces::IPlot1 * EditPlot(int, int) = 0;  // virtual slot 6
    // No separate body
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(int, int) const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::Interfaces::IPlot1 * EditPlot(const GameCore::PlotCoord &) = 0;  // virtual slot 8
    // No separate body
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(const GameCore::PlotCoord &) const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::Interfaces::IPlot1 * EditAdjacentPlot(const GameCore::PlotCoord &, GameCore::DirectionTypes) = 0;  // virtual slot 10
    // No separate body
    virtual const GameCore::Interfaces::IPlot1 * GetAdjacentPlot(const GameCore::PlotCoord &, GameCore::DirectionTypes) const = 0;  // virtual slot 11
    // No separate body
    virtual int GetPlotDistance(const GameCore::PlotCoord &, const GameCore::PlotCoord &) const = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::PlotCoord GetPlotCoord(int, int) const = 0;  // virtual slot 13
    // No separate body
    virtual GameCore::PlotCoord GetPlotCoord(const GameCore::PlotCoord &) const = 0;  // virtual slot 14
    // No separate body
    virtual GameCore::PlotCoord GetPlotCoord(int) const = 0;  // virtual slot 15
    // No separate body
    virtual GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord &, const GameCore::PlotCoord &) const = 0;  // virtual slot 16
    // No separate body
    virtual GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord &, GameCore::DirectionTypes) const = 0;  // virtual slot 17
    // No separate body
    virtual uint32 GetPlotIndex(GameCore::PlotCoord) const = 0;  // virtual slot 18
    // No separate body
    virtual int GetPlotCount() const = 0;  // virtual slot 19
    // No separate body
    virtual GameCore::Interfaces::IMapUnits1 * EditUnits() = 0;  // virtual slot 20
    // No separate body
    virtual const GameCore::Interfaces::IMapUnits1 * GetUnits() const = 0;  // virtual slot 21
    // No separate body
    virtual GameCore::Interfaces::IMapCities1 * EditCities() = 0;  // virtual slot 22
    // No separate body
    virtual const GameCore::Interfaces::IMapCities1 * GetCities() const = 0;  // virtual slot 23
    // No separate body
    virtual const GameCore::Player::ComponentID GetCity(int, int) const = 0;  // virtual slot 24
    // No separate body
    virtual const GameCore::Player::ComponentID GetDistrict(int, int) const = 0;  // virtual slot 25
    // No separate body
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int, int, uint) const = 0;  // virtual slot 26
    // No separate body
    virtual void FillCache(GameCore::Map::Reflection::Constants1 *) const = 0;  // virtual slot 27
    // No separate body
    virtual void FillCache(GameCore::Map::Reflection::Counts1 *, bool) const = 0;  // virtual slot 28
    // No separate body
    virtual void FillCache(GameCore::Map::Reflection::Resources1 *, bool) const = 0;  // virtual slot 29
};
}
#endif // XP2 scaffold
