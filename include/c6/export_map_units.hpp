#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapUnits
namespace GameCore::Exports {
class MapUnits : public GameCore::Interfaces::IMapUnits1 {
public:
    // XP2 declaration 0x2c8c050
    MapUnits(const GameCore::Map::UnitContainer * pkMapUnits);
    // XP2 declaration 0x2c8c090
    MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits);
    // XP2 declaration 0x2c8c0d0
    ~MapUnits();
    // XP2 declaration 0x2c8c0e0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8c150
    virtual int GetLayerCount() const;  // virtual slot 2
    // XP2 declaration 0x2c8c170
    virtual int GetLayerIDIndex(uint uiLayerID) const;  // virtual slot 3
    // XP2 declaration 0x2c8c190
    virtual uint GetLayerIndexID(int iLayerIndex) const;  // virtual slot 4
    // XP2 declaration 0x2c8c1b0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, uint uiLayerID) const;  // virtual slot 5
    // XP2 declaration 0x2c8c1d0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int iX, int iY, int iLayerIndex) const;  // virtual slot 6
    // XP2 declaration 0x2c8c1f0
    virtual uint GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const;  // virtual slot 7
    // XP2 declaration 0x2c8c210
    virtual int GetUnitCount(int iX, int iY, uint uiLayerID) const;  // virtual slot 8
    // XP2 declaration 0x2c8c230
    virtual int GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const;  // virtual slot 9
protected:
    const GameCore::Map::UnitContainer * m_pkMapUnits;  // offset 0x8
    const GameCore::Cache::Map::UnitContainer * m_pkCacheMapUnits;  // offset 0x10
    // XP2 declaration 0x2c8c140
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8c290
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8c2a0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8c030
    static void operator delete(void * p);
    // XP2 declaration 0x2c8c040
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
