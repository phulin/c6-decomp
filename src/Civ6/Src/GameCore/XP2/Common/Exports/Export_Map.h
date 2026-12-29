#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Interfaces { class ICvUnknown; }
namespace GameCore::Interfaces { class IMapCities1; }
namespace GameCore::Interfaces { class IPlot1; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Reflection { struct Constants1; }
namespace GameCore::Map::Reflection { struct Counts1; }
namespace GameCore::Map::Reflection { struct Resources1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Exports {

class Map : public GameCore::Interfaces::IMap1 {
protected:
    GameCore::Map::Instance * m_pkMap;
    const GameCore::Cache::Map::Instance * m_pkCacheMap;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c89920
    Map(GameCore::Map::Instance * pkMap);
    // XP2 declaration 0x2c89960
    Map(const GameCore::Cache::Map::Instance * pkMap);
    // XP2 declaration 0x2c899a0
    ~Map();
    // XP2 declaration 0x2c899b0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c89a20
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(::Types::GUID guidInterface);
    // XP2 declaration 0x2c89ae0
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(::Types::GUID guidInterface) const;
    // XP2 declaration 0x2c89d60
    virtual GameCore::Interfaces::IPlot1 * EditPlot(uint uiPlotIndex);
    // XP2 declaration 0x2c89dc0
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(uint uiPlotIndex) const;
    // XP2 declaration 0x2c89e50
    virtual GameCore::Interfaces::IPlot1 * EditPlot(int iX, int iY);
    // XP2 declaration 0x2c89eb0
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(int iX, int iY) const;
    // XP2 declaration 0x2c89f40
    virtual GameCore::Interfaces::IPlot1 * EditPlot(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2c89fa0
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8a030
    virtual GameCore::Interfaces::IPlot1 * EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2c8a0a0
    virtual const GameCore::Interfaces::IPlot1 * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2c8a100
    virtual int GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const;
    // XP2 declaration 0x2c8a170
    virtual GameCore::PlotCoord GetPlotCoord(int iPlotX, int iPlotY) const;
    // XP2 declaration 0x2c8a280
    virtual GameCore::PlotCoord GetPlotCoord(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8a3a0
    virtual GameCore::PlotCoord GetPlotCoord(int iIndex) const;
    // XP2 declaration 0x2c8a150
    virtual GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const;
    // XP2 declaration 0x2c8a120
    virtual GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2c8a440
    virtual uint32 GetPlotIndex(GameCore::PlotCoord kCoord) const;
    // XP2 declaration 0x2c8a4d0
    virtual int GetPlotCount() const;
    // XP2 declaration 0x2c8a4f0
    virtual GameCore::Interfaces::IMapUnits1 * EditUnits();
    // XP2 declaration 0x2c8a540
    virtual const GameCore::Interfaces::IMapUnits1 * GetUnits() const;
    // XP2 declaration 0x2c8a5b0
    virtual GameCore::Interfaces::IMapCities1 * EditCities();
    // XP2 declaration 0x2c8a600
    virtual const GameCore::Interfaces::IMapCities1 * GetCities() const;
    // XP2 declaration 0x2c8a670
    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const;
    // XP2 declaration 0x2c8a6b0
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const;
    // XP2 declaration 0x2c8a6f0
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x2c8a720
    virtual void FillCache(GameCore::Map::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c8a740
    virtual void FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c8a760
    virtual void FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const;
protected:
    // XP2 declaration 0x2c89a10
    virtual void Destroy();
    // XP2 declaration 0x2c8a7c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8a7d0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c89900
    static void operator delete(void * p);
    // XP2 declaration 0x2c89910
    static void * operator new(size_t bytes);
};

inline unsigned int Map::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Map::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Map::~Map() = default;
}
