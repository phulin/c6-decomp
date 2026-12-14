#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IMap1.hpp"

namespace GameCore::Exports {

class Map : public GameCore::Interfaces::IMap1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    Map(GameCore::Map::Instance * pkMap);
    Map(const GameCore::Cache::Map::Instance * pkMap);
    ~Map();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c89a20
    GameCore::Interfaces::ICvUnknown * EditComponent(::Types::GUID guidInterface) override;
    // XP2 declaration 0x2c89ae0
    const GameCore::Interfaces::ICvUnknown * GetComponent(::Types::GUID guidInterface) const override;
    // XP2 declaration 0x2c89d60
    GameCore::Interfaces::IPlot1 * EditPlot(unsigned int uiPlotIndex) override;
    // XP2 declaration 0x2c89dc0
    const GameCore::Interfaces::IPlot1 * GetPlot(unsigned int uiPlotIndex) const override;
    // XP2 declaration 0x2c89e50
    GameCore::Interfaces::IPlot1 * EditPlot(int iX, int iY) override;
    // XP2 declaration 0x2c89eb0
    const GameCore::Interfaces::IPlot1 * GetPlot(int iX, int iY) const override;
    // XP2 declaration 0x2c89f40
    GameCore::Interfaces::IPlot1 * EditPlot(const GameCore::PlotCoord & kLocation) override;
    // XP2 declaration 0x2c89fa0
    const GameCore::Interfaces::IPlot1 * GetPlot(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c8a030
    GameCore::Interfaces::IPlot1 * EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) override;
    // XP2 declaration 0x2c8a0a0
    const GameCore::Interfaces::IPlot1 * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const override;
    // XP2 declaration 0x2c8a100
    int GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const override;
    // XP2 declaration 0x2c8a120
    GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const override;
    // XP2 declaration 0x2c8a150
    GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const override;
    // XP2 declaration 0x2c8a170
    GameCore::PlotCoord GetPlotCoord(int iPlotX, int iPlotY) const override;
    // XP2 declaration 0x2c8a280
    GameCore::PlotCoord GetPlotCoord(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c8a3a0
    GameCore::PlotCoord GetPlotCoord(int iIndex) const override;
    // XP2 declaration 0x2c8a440
    uint32_t GetPlotIndex(GameCore::PlotCoord kCoord) const override;
    // XP2 declaration 0x2c8a4d0
    int GetPlotCount() const override;
    // XP2 declaration 0x2c8a4f0
    GameCore::Interfaces::IMapUnits1 * EditUnits() override;
    // XP2 declaration 0x2c8a540
    const GameCore::Interfaces::IMapUnits1 * GetUnits() const override;
    // XP2 declaration 0x2c8a5b0
    GameCore::Interfaces::IMapCities1 * EditCities() override;
    // XP2 declaration 0x2c8a600
    const GameCore::Interfaces::IMapCities1 * GetCities() const override;
    // XP2 declaration 0x2c8a670
    const GameCore::Player::ComponentID GetCity(int iX, int iY) const override;
    // XP2 declaration 0x2c8a6b0
    const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const override;
    // XP2 declaration 0x2c8a6f0
    const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, unsigned int uiLayerID) const override;
    // XP2 declaration 0x2c8a720
    void FillCache(GameCore::Map::Reflection::Constants1 * pkData) const override;
    // XP2 declaration 0x2c8a740
    void FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const override;
    // XP2 declaration 0x2c8a760
    void FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Map::Instance * m_pkMap;  // 0x8
    const GameCore::Cache::Map::Instance * m_pkCacheMap;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
