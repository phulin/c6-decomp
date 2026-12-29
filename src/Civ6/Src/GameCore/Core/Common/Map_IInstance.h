#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

enum class UnitLayers : uint { ANY_LAYER = static_cast<uint>(-1), INVALID_UNIT_LAYER = static_cast<uint>(-1), PRIMARY_UNIT_LAYER_ID = 0, };

enum class EdgeNeighborDir : int { NORTH = 0, NORTHEAST = 1, EAST = 2, SOUTHEAST = 3, SOUTH = 4, SOUTHWEST = 5, WEST = 6, NORTHWEST = 7, INVALID = -1, };

} // namespace GameCore::Map

namespace Data { class TypedVariantManager; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Map::Area { class Container; }
namespace GameCore::Map { class CityContainer; }
namespace GameCore::Map::Component { class IInstance; }
namespace GameCore::Map::Landmass { class Container; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Region { class Container; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore { struct PlotCoord; }
struct HEXVec_i;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Map {

class IInstance : public GameCore::Interfaces::ICore, public CoreComponentContainer<GameCore::Map::Component::IInstance> {
    struct ComponentEntry;
    using ComponentRegistry = std::vector<GameCore::Map::IInstance::ComponentEntry, std::allocator<GameCore::Map::IInstance::ComponentEntry> >;
protected:
    GameCore::Game::IInstance * m_pkParent;
    GameCore::Map::Reflection::Constants1 m_kConstants;
private:
    struct ComponentEntry {
        uint m_uiID;
        ::String::BasicA m_szID;
        GameCore::Map::CreateComponentFunc m_kCreator;
    };
protected:
    GameCore::Map::IInstance::ComponentRegistry m_kComponentRegistry;
public:
    IInstance();
    // XP2 declaration 0x2a44360
    IInstance(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a443c0
    // XP2 declaration 0x2a443f0
    virtual ~IInstance();
    // XP2 declaration 0x2a44400
    uint RegisterComponent(const char * pszComponentName, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a44510
    virtual void RegisterComponents();
    // XP2 declaration 0x2a44520
    virtual void CreateComponents();
    // XP2 declaration 0x2a44630
    virtual bool ReadComponents(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2a44660
    virtual bool WriteComponents(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2143670
    bool IsPlot(int iX, int iY) const;
    // XP2 declaration 0x27993b0
    bool IsPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2799070
    bool IsPlot(uint uiIndex) const;
    // XP2 declaration 0x2036a60
    int GetPlotCount() const;
    // XP2 declaration 0x21436b0
    int GetPlotIndex(int iX, int iY) const;
    // XP2 declaration 0x20a8e50
    int GetPlotIndex(const GameCore::PlotCoord & kCoord) const;
    // XP2 declaration 0x2143600
    int GetPlotIndexFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const;
    // XP2 declaration 0x2143560
    int GetPlotIndexFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const;
    // XP2 declaration 0x21a3ee0
    GameCore::PlotCoord GetPlotXY(int iIndex) const;
    // XP2 declaration 0x2a44760
    int GetPlotLatitude(int iX, int iY) const;
    // XP2 declaration 0x2a44690
    int GetMaxPlotDistance() const;
    // XP2 declaration 0x2004f20
    int GetGridWidth() const;
    // XP2 declaration 0x21436d0
    int GetGridHeight() const;
    // XP2 declaration 0x2d072d0
    FGXInt2 GetGridDimensions() const;
    // XP2 declaration 0x2a460f0
    int GetTopLatitude() const;
    // XP2 declaration 0x2a46100
    int GetBottomLatitude() const;
    // XP2 declaration 0x2799060
    GameCore::MapSizeTypes GetMapSize() const;
    // XP2 declaration 0x2004f10
    bool IsWrapX() const;
    // XP2 declaration 0x2166e60
    bool IsWrapY() const;
    virtual GameCore::Map::Plot::Instance * EditPlot(int) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlot(int) const = 0;
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(int) const = 0;
    virtual GameCore::Map::Plot::Instance * EditPlot(int, int) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlot(int, int) const = 0;
    virtual GameCore::Map::Plot::Instance * EditPlot(const GameCore::PlotCoord &) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlot(const GameCore::PlotCoord &) const = 0;
    GameCore::Map::Plot::Instance * EditPlot(const HEXVec_i &);
    const GameCore::Map::Plot::Instance * GetPlot(const HEXVec_i & kLocation) const;
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(int, int) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlotCheckInvalid(int, int) const = 0;
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(const GameCore::PlotCoord &) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlotCheckInvalid(const GameCore::PlotCoord &) const = 0;
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int, int) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(int, int) const = 0;
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(const GameCore::PlotCoord &) = 0;
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(const GameCore::PlotCoord &) const = 0;
    // XP2 declaration 0x243d0b0
    GameCore::Map::Plot::Instance * EditPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY);
    // XP2 declaration 0x2104a50
    const GameCore::Map::Plot::Instance * GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const;
    // XP2 declaration 0x242d640
    GameCore::Map::Plot::Instance * EditPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange);
    // XP2 declaration 0x2103f20
    const GameCore::Map::Plot::Instance * GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const;
    // XP2 declaration 0x2bd7ae0
    GameCore::Map::Plot::Instance * EditAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x1fe6bb0
    const GameCore::Map::Plot::Instance * GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const;
    const GameCore::Map::Plot::Instance * GetAdjacentPlot(int, GameCore::DirectionTypes) const;
    // XP2 declaration 0x2bd7bd0
    GameCore::Map::Plot::Instance * EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x1fe2450
    const GameCore::Map::Plot::Instance * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    GameCore::PlotCoord GetAdjacentPlotLocation(int, int, GameCore::DirectionTypes) const;
    // XP2 declaration 0x2426a30
    GameCore::PlotCoord GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2d61480
    int GetAdjacentPlotIndex(int iIndex, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2a447f0
    void IterateNeighbors(int iX, int iY, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a449e0
    void IterateNeighbors(const GameCore::PlotCoord & kLocation, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44a50
    void IterateNeighbors(const GameCore::Map::Plot::Instance * pPlot, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44ad0
    void IterateRing(int iX, int iY, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44c90
    void IterateRing(const GameCore::PlotCoord & kLocation, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44d00
    void IterateRing(const GameCore::Map::Plot::Instance * pPlot, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44d80
    void IterateRingClockwise(int iX, int iY, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44f40
    void IterateRingClockwise(const GameCore::PlotCoord & kLocation, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a44fb0
    void IterateRingClockwise(const GameCore::Map::Plot::Instance * pPlot, uint iRange, std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const;
    // XP2 declaration 0x2a45030
    void IterateEdgeNeighbors(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, std::function<void (const GameCore::Map::Plot::Instance *, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)> FUNC) const;
    // XP2 declaration 0x2a450a0
    void IterateEdgeNeighbors(const GameCore::Map::Plot::Instance * pPlot, GameCore::DirectionTypes eEdge, std::function<void (const GameCore::Map::Plot::Instance *, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)> FUNC) const;
    // XP2 declaration 0x2a453a0
    void IterateEdgeEndpoints(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, std::function<void (const GameCore::Map::Plot::Instance *, GameCore::Map::EdgeNeighborDir)> FUNC) const;
    // XP2 declaration 0x2a455f0
    void IterateEdgeEndpoints(const GameCore::Map::Plot::Instance * pPlot, GameCore::DirectionTypes eEdge, std::function<void (const GameCore::Map::Plot::Instance *, GameCore::Map::EdgeNeighborDir)> FUNC) const;
    GameCore::Map::Plot::Instance * EditPlotAtHex(int, int);
    // XP2 declaration 0x2103f80
    const GameCore::Map::Plot::Instance * GetPlotAtHex(int iHexX, int iHexY) const;
    // XP2 declaration 0x2004e60
    int GetPlotDistance(int iX1, int iY1, int iX2, int iY2) const;
    // XP2 declaration 0x2003680
    int GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const;
    // XP2 declaration 0x21a38c0
    int GetPlotDistance(int iSourceIndex, int iDestIndex) const;
    // XP2 declaration 0x26b0ee0
    GameCore::DirectionTypes GetDirectionToPlot(int iSourceX, int iSourceY, int iDestX, int iDestY) const;
    // XP2 declaration 0x285f8a0
    GameCore::DirectionTypes GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const;
    // XP2 declaration 0x2d613f0
    GameCore::DirectionTypes GetDirectionToPlot(int iSource, int iDest) const;
    virtual const GameCore::Map::UnitContainer & GetUnits() const = 0;
    virtual GameCore::Map::UnitContainer & EditUnits() = 0;
    virtual const GameCore::Map::CityContainer & GetCities() const = 0;
    virtual GameCore::Map::CityContainer & EditCities() = 0;
    virtual const GameCore::Map::Area::Container & GetAreas() const = 0;
    virtual GameCore::Map::Area::Container & EditAreas() = 0;
    virtual const GameCore::Map::Continent::ContVector & GetContinents() const = 0;
    virtual GameCore::Map::Continent::ContVector & EditContinents() = 0;
    virtual const GameCore::Map::Landmass::Container & GetLandmasses() const = 0;
    virtual GameCore::Map::Landmass::Container & EditLandmasses() = 0;
    virtual const GameCore::Map::Region::Container & GetRegions() const = 0;
    virtual GameCore::Map::Region::Container & EditRegions() = 0;
    // XP2 declaration 0x2a45890
    bool AreSameArea(const GameCore::PlotCoord & coord1, const GameCore::PlotCoord & coord2) const;
    // XP2 declaration 0x2a458f0
    bool IsNearContinent(const GameCore::Map::Plot::Instance * pkPlot, GameCore::ContinentTypes eContinent, int iRange) const;
    virtual int GetLandPlotCount() const = 0;
    virtual int GetOwnedPlotCount() const = 0;
    virtual int GetResourceCount(GameCore::ResourceTypes) const = 0;
    virtual int GetLandResourceCount(GameCore::ResourceTypes) const = 0;
    virtual int GetFeatureCount(GameCore::FeatureTypes) const = 0;
    virtual int GetNaturalWonderCount() const = 0;
    // XP2 declaration 0x2a45670
    bool FindWater(GameCore::Map::Plot::Instance * pPlot, int iRange, bool bFreshWater) const;
    // XP2 declaration 0x2a457a0
    bool FindSecondContinent(GameCore::Map::Plot::Instance * pPlot, int iRange) const;
    // XP2 declaration 0x2a459a0
    ::Data::TypedVariantManager * GetPropertyValueManager() const;
protected:
    // XP2 declaration 0x2a44590
    virtual void InitializeComponents();
    // XP2 declaration 0x2a445e0
    virtual void UninitializeComponents();
};

// Linux XP2 RVA 0x2799070
inline bool IInstance::IsPlot(uint uiIndex) const {
    return GetPlotCount() > uiIndex;
}

// Linux XP2 RVA 0x2036a60
inline int IInstance::GetPlotCount() const {
    return m_kConstants.m_iGridSize;
}

// Linux XP2 RVA 0x2004f20
inline int IInstance::GetGridWidth() const {
    return m_kConstants.m_iGridWidth;
}

// Linux XP2 RVA 0x2a460f0
inline int IInstance::GetTopLatitude() const {
    return m_kConstants.m_iTopLatitude;
}

// Linux XP2 RVA 0x2a46100
inline int IInstance::GetBottomLatitude() const {
    return m_kConstants.m_iBottomLatitude;
}

// Linux XP2 RVA 0x2004f10
inline bool IInstance::IsWrapX() const {
    return m_kConstants.m_bWrapX;
}

// Linux XP2 RVA 0x21436d0
inline int IInstance::GetGridHeight() const {
    return m_kConstants.m_iGridHeight;
}

// Linux XP2 RVA 0x21436b0
inline int IInstance::GetPlotIndex(int iX, int iY) const {
    return iX + iY * GetGridWidth();
}

// Linux XP2 RVA 0x2166e60
inline bool IInstance::IsWrapY() const {
    return m_kConstants.m_bWrapY;
}

// Linux XP2 RVA 0x2143670
inline bool IInstance::IsPlot(int iX, int iY) const {
    return iX >= 0 && iX < GetGridWidth() && iY >= 0 && iY < GetGridHeight();
}

// Linux XP2 RVA 0x27993b0
inline bool IInstance::IsPlot(const GameCore::PlotCoord & kLocation) const {
    return kLocation.x >= 0 && kLocation.x < GetGridWidth() && kLocation.y >= 0 && kLocation.y < GetGridHeight();
}

// Linux XP2 RVA 0x21a3ee0
inline GameCore::PlotCoord IInstance::GetPlotXY(int iIndex) const {
    const int x = iIndex % GetGridWidth();
    const int width = GetGridWidth();
    const int y = iIndex / width;
    return PlotCoord(x, y);
}

inline GameCore::MapSizeTypes IInstance::GetMapSize() const {
    return m_kConstants.m_eMapSizeType;
}
}
namespace GameCore::Map {
inline FGXInt2 IInstance::GetGridDimensions() const {
    return FGXInt2{GetGridWidth(), GetGridHeight()};
}
}

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"

namespace GameCore::Map {

// XP2 inlines the hex overload at 0x2d1ac91 (lines 63–64).
inline __attribute__((always_inline)) const Plot::Instance* IInstance::GetPlot(const HEXVec_i& kLocation) const {
    const PlotCoord loc(Hexspace::XToPlotX(kLocation.i, kLocation.j), kLocation.j);
    return GetPlot(loc);
}

} // namespace GameCore::Map

#include <algorithm>
#include <cstdlib>

namespace GameCore::Map {

// Linux XP2 RVA 0x20a8e50
inline int IInstance::GetPlotIndex(const GameCore::PlotCoord & kCoord) const {
    const int row = kCoord.y;
    const int index = row * GetGridWidth();
    return index + kCoord.x;
}

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
