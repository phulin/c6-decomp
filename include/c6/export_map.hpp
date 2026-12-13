#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Map
namespace GameCore::Exports {
class Map : public GameCore::Interfaces::IMap1 {
public:
    // XP2 declaration 0x2c89920
    Map(GameCore::Map::Instance * pkMap);
    // XP2 declaration 0x2c89960
    Map(const GameCore::Cache::Map::Instance * pkMap);
    // XP2 declaration 0x2c899a0
    ~Map();
    // XP2 declaration 0x2c899b0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c89a20
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(Types::GUID guidInterface);  // virtual slot 2
    // XP2 declaration 0x2c89ae0
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(Types::GUID guidInterface) const;  // virtual slot 3
    // XP2 declaration 0x2c89d60
    virtual GameCore::Interfaces::IPlot1 * EditPlot(uint uiPlotIndex);  // virtual slot 4
    // XP2 declaration 0x2c89dc0
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(uint uiPlotIndex) const;  // virtual slot 5
    // XP2 declaration 0x2c89e50
    virtual GameCore::Interfaces::IPlot1 * EditPlot(int iX, int iY);  // virtual slot 6
    // XP2 declaration 0x2c89eb0
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(int iX, int iY) const;  // virtual slot 7
    // XP2 declaration 0x2c89f40
    virtual GameCore::Interfaces::IPlot1 * EditPlot(const GameCore::PlotCoord & kLocation);  // virtual slot 8
    // XP2 declaration 0x2c89fa0
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(const GameCore::PlotCoord & kLocation) const;  // virtual slot 9
    // XP2 declaration 0x2c8a030
    virtual GameCore::Interfaces::IPlot1 * EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection);  // virtual slot 10
    // XP2 declaration 0x2c8a0a0
    virtual const GameCore::Interfaces::IPlot1 * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;  // virtual slot 11
    // XP2 declaration 0x2c8a100
    virtual int GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const;  // virtual slot 12
    // XP2 declaration 0x2c8a170
    virtual GameCore::PlotCoord GetPlotCoord(int iPlotX, int iPlotY) const;  // virtual slot 13
    // XP2 declaration 0x2c8a280
    virtual GameCore::PlotCoord GetPlotCoord(const GameCore::PlotCoord & kLocation) const;  // virtual slot 14
    // XP2 declaration 0x2c8a3a0
    virtual GameCore::PlotCoord GetPlotCoord(int iIndex) const;  // virtual slot 15
    // XP2 declaration 0x2c8a150
    virtual GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const;  // virtual slot 16
    // XP2 declaration 0x2c8a120
    virtual GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;  // virtual slot 17
    // XP2 declaration 0x2c8a440
    virtual uint32 GetPlotIndex(GameCore::PlotCoord kCoord) const;  // virtual slot 18
    // XP2 declaration 0x2c8a4d0
    virtual int GetPlotCount() const;  // virtual slot 19
    // XP2 declaration 0x2c8a4f0
    virtual GameCore::Interfaces::IMapUnits1 * EditUnits();  // virtual slot 20
    // XP2 declaration 0x2c8a540
    virtual const GameCore::Interfaces::IMapUnits1 * GetUnits() const;  // virtual slot 21
    // XP2 declaration 0x2c8a5b0
    virtual GameCore::Interfaces::IMapCities1 * EditCities();  // virtual slot 22
    // XP2 declaration 0x2c8a600
    virtual const GameCore::Interfaces::IMapCities1 * GetCities() const;  // virtual slot 23
    // XP2 declaration 0x2c8a670
    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const;  // virtual slot 24
    // XP2 declaration 0x2c8a6b0
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const;  // virtual slot 25
    // XP2 declaration 0x2c8a6f0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, uint uiLayerID) const;  // virtual slot 26
    // XP2 declaration 0x2c8a720
    virtual void FillCache(GameCore::Map::Reflection::Constants1 * pkData) const;  // virtual slot 27
    // XP2 declaration 0x2c8a740
    virtual void FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const;  // virtual slot 28
    // XP2 declaration 0x2c8a760
    virtual void FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const;  // virtual slot 29
protected:
    GameCore::Map::Instance * m_pkMap;  // offset 0x8
    const GameCore::Cache::Map::Instance * m_pkCacheMap;  // offset 0x10
    // XP2 declaration 0x2c89a10
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8a7c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8a7d0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c89900
    static void operator delete(void * p);
    // XP2 declaration 0x2c89910
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
