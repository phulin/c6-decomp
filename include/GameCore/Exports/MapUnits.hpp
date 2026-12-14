#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IMapUnits1.hpp"

namespace GameCore::Exports {

class MapUnits : public GameCore::Interfaces::IMapUnits1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    MapUnits(const GameCore::Map::UnitContainer * pkMapUnits);
    MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits);
    ~MapUnits();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8c150
    int GetLayerCount() const override;
    // XP2 declaration 0x2c8c170
    int GetLayerIDIndex(unsigned int uiLayerID) const override;
    // XP2 declaration 0x2c8c190
    unsigned int GetLayerIndexID(int iLayerIndex) const override;
    // XP2 declaration 0x2c8c1b0
    const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, unsigned int uiLayerID) const override;
    // XP2 declaration 0x2c8c1d0
    const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int iX, int iY, int iLayerIndex) const override;
    // XP2 declaration 0x2c8c1f0
    unsigned int GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const override;
    // XP2 declaration 0x2c8c210
    int GetUnitCount(int iX, int iY, unsigned int uiLayerID) const override;
    // XP2 declaration 0x2c8c230
    int GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Map::UnitContainer * m_pkMapUnits;  // 0x8
    const GameCore::Cache::Map::UnitContainer * m_pkCacheMapUnits;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
