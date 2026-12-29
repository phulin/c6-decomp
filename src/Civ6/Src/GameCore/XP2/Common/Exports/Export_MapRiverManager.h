#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::River { class Manager; }
namespace GameCore::Map::Reflection { struct RiverFlood1; }
namespace GameCore::Map::River { class Manager; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapRiverManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapRiverManager : public GameCore::Interfaces::IMapRiverManager1 {
protected:
    const GameCore::Map::River::Manager * m_pkMapRiverManager;
    const GameCore::Cache::Map::River::Manager * m_pkCacheMapRiverManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8b800
    MapRiverManager(const GameCore::Map::River::Manager * pkMapRiverManager);
    // XP2 declaration 0x2c8b840
    MapRiverManager(const GameCore::Cache::Map::River::Manager * pkMapRiverManager);
    // XP2 declaration 0x2c8b880
    ~MapRiverManager();
    // XP2 declaration 0x2c8b890
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8b900
    virtual uint GetNumRivers() const;
    // XP2 declaration 0x2c8b940
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2c8b990
    virtual GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x2c8b9f0
    virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    // XP2 declaration 0x2c8ba50
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2c8bab0
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2c8bb10
    virtual int GetNumFloodableRivers() const;
    // XP2 declaration 0x2c8bb50
    virtual int GetNumFloods() const;
    // XP2 declaration 0x2c8bb90
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2c8bbe0
    virtual bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2c8bc30
    virtual bool IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const;
protected:
    // XP2 declaration 0x2c8b8f0
    virtual void Destroy();
    // XP2 declaration 0x2c8bcb0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8bcc0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8b7e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b7f0
    static void * operator new(size_t bytes);
};

inline unsigned int MapRiverManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapRiverManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapRiverManager::~MapRiverManager() = default;
}
