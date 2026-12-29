#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class UnitContainer; }
namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapUnits : public GameCore::Interfaces::IMapUnits1 {
protected:
    const GameCore::Map::UnitContainer * m_pkMapUnits;
    const GameCore::Cache::Map::UnitContainer * m_pkCacheMapUnits;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8c050
    MapUnits(const GameCore::Map::UnitContainer * pkMapUnits);
    // XP2 declaration 0x2c8c090
    MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits);
    // XP2 declaration 0x2c8c0d0
    ~MapUnits();
    // XP2 declaration 0x2c8c0e0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8c150
    virtual int GetLayerCount() const;
    // XP2 declaration 0x2c8c170
    virtual int GetLayerIDIndex(uint uiLayerID) const;
    // XP2 declaration 0x2c8c190
    virtual uint GetLayerIndexID(int iLayerIndex) const;
    // XP2 declaration 0x2c8c1b0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x2c8c1d0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int iX, int iY, int iLayerIndex) const;
    // XP2 declaration 0x2c8c1f0
    virtual uint GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const;
    // XP2 declaration 0x2c8c210
    virtual int GetUnitCount(int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x2c8c230
    virtual int GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const;
protected:
    // XP2 declaration 0x2c8c140
    virtual void Destroy();
    // XP2 declaration 0x2c8c290
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8c2a0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8c030
    static void operator delete(void * p);
    // XP2 declaration 0x2c8c040
    static void * operator new(size_t bytes);
};

inline unsigned int MapUnits::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapUnits::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapUnits::~MapUnits() = default;
}
