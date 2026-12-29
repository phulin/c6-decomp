#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Terrain { class Manager; }
namespace GameCore::Map::Reflection { struct CoastalLowLand1; }
namespace GameCore::Map::Reflection { struct CoastalLowLandProtection1; }
namespace GameCore::Map::Terrain { class Manager; }
namespace GameCore::Player { class CityID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapTerrain.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapTerrainManager : public GameCore::Interfaces::IMapTerrainManager1 {
protected:
    const GameCore::Map::Terrain::Manager * m_pkMapTerrainManager;
    const GameCore::Cache::Map::Terrain::Manager * m_pkCacheMapTerrainManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8bd40
    MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager);
    // XP2 declaration 0x2c8bd80
    MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager);
    // XP2 declaration 0x2c8bdc0
    ~MapTerrainManager();
    // XP2 declaration 0x2c8bdd0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8be40
    virtual GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const;
    // XP2 declaration 0x2c8be80
    virtual bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2c8beb0
    virtual bool IsSubmerged(int iPlotIndex) const;
    // XP2 declaration 0x2c8bee0
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
    // XP2 declaration 0x2c8bf10
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const;
    // XP2 declaration 0x2c8bf30
    virtual void GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;
protected:
    // XP2 declaration 0x2c8be30
    virtual void Destroy();
    // XP2 declaration 0x2c8bfc0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8bfd0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8bd20
    static void operator delete(void * p);
    // XP2 declaration 0x2c8bd30
    static void * operator new(size_t bytes);
};

inline unsigned int MapTerrainManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapTerrainManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapTerrainManager::~MapTerrainManager() = default;
}
