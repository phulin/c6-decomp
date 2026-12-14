#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapUnits1.hpp"

namespace xp2::GameCore::Exports {

class MapUnits : public GameCore::Interfaces::IMapUnits1 {
public:
    // XP2 declaration 0x2c8c030
    static void operator delete(void * p);
    // XP2 declaration 0x2c8c040
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8c050
    MapUnits(const GameCore::Map::UnitContainer * pkMapUnits);
    // XP2 declaration 0x2c8c090
    MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits);
    // XP2 declaration 0x2c8c0d0
    ~MapUnits();
    // XP2 declaration 0x2c8c0e0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8c140
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8c150
    virtual int GetLayerCount() const;
    // XP2 declaration 0x2c8c170
    virtual int GetLayerIDIndex(unsigned int uiLayerID) const;
    // XP2 declaration 0x2c8c190
    virtual unsigned int GetLayerIndexID(int iLayerIndex) const;
    // XP2 declaration 0x2c8c1b0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, unsigned int uiLayerID) const;
    // XP2 declaration 0x2c8c1d0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int iX, int iY, int iLayerIndex) const;
    // XP2 declaration 0x2c8c1f0
    virtual unsigned int GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const;
    // XP2 declaration 0x2c8c210
    virtual int GetUnitCount(int iX, int iY, unsigned int uiLayerID) const;
    // XP2 declaration 0x2c8c230
    virtual int GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const;
protected:
    // XP2 declaration 0x2c8c290
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8c2a0
    unsigned int DecrementReference();
private:
    const GameCore::Map::UnitContainer * m_pkMapUnits;  // 0x8
    const GameCore::Cache::Map::UnitContainer * m_pkCacheMapUnits;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
