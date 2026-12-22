#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include <cstdlib>
#include <algorithm>
#include "GameCore/Map/IInstance.inl"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "HEXVec_i.hpp"
#include "TFGXInt2.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "CoreComponentContainerReader.hpp"
#include "CoreComponentContainerWriter.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/EdgeNeighborDir.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "String/Functions.hpp"

// Linux XP2 RVA 0x2a44510
void GameCore::Map::IInstance::RegisterComponents() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2799070
bool IInstance::IsPlot(uint index) const {
    return index < GetPlotCount();
}

// Linux XP2 RVA 0x2a44690
int IInstance::GetMaxPlotDistance() const {
    const auto x = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto y = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    if (GetPlotDistance(0, 0, x, y) <= 0) return 1;
    const auto maxX = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto maxY = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    return GetPlotDistance(0, 0, maxX, maxY);
}

// Linux XP2 RVA 0x2a459a0
::Data::TypedVariantManager * IInstance::GetPropertyValueManager() const {
    return Data::TypedVariantManager::GetDefault();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a44360
IInstance::IInstance(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_kConstants = {0, 0, 0, 90, -90, static_cast<GameCore::MapSizeTypes>(-1), false, false};
}

// Linux XP2 RVA 0x2a443c0
IInstance::~IInstance() {
}

// Linux XP2 RVA 0x2a44400
uint IInstance::RegisterComponent(const char * pszComponentName, GameCore::Map::CreateComponentFunc kFunc) {
    if (!pszComponentName) return static_cast<uint>(-1);

    const uint uiComponentID = GameCore::Utilities::MakeHash(pszComponentName);
    uint uiIndex = 0;
    auto itr = m_kComponentRegistry.begin();
    for (; itr != m_kComponentRegistry.end(); ++itr, ++uiIndex) {
        if (itr->m_uiID == uiComponentID) break;
    }

    if (itr != m_kComponentRegistry.end()) {
        itr->m_uiID = uiComponentID;
        itr->m_szID = pszComponentName;
        itr->m_kCreator = kFunc;
        return uiIndex;
    }

    ComponentEntry kEntry;
    kEntry.m_uiID = uiComponentID;
    kEntry.m_szID = pszComponentName;
    kEntry.m_kCreator = kFunc;
    uiIndex = static_cast<uint>(m_kComponentRegistry.size());
    m_kComponentRegistry.push_back(std::move(kEntry));
    return uiIndex;
}

// Linux XP2 RVA 0x2a44520
void IInstance::CreateComponents() {
    for (const auto & entry : m_kComponentRegistry) {
        AddComponent(entry.m_kCreator(this), entry.m_szID.c_str());
    }
}

// Linux XP2 RVA 0x2a44590
void IInstance::InitializeComponents() {
    uint index = 0;
    while (index < GetComponentCount()) {
        auto * component = EditComponentByIndex(index);
        component->Initialize(this);
        ++index;
    }
}

// Linux XP2 RVA 0x2a445e0
void IInstance::UninitializeComponents() {
    uint count = GetComponentCount();
    while (count != 0) {
        --count;
        auto * component = EditComponentByIndex(count);
        component->Uninitialize();
    }
}

// Linux XP2 RVA 0x2a44630
bool IInstance::ReadComponents(::Serialization::IStream & loadFrom) {
    CoreComponentContainerReader<GameCore::Map::IInstance, 1u, 256u> reader(this);
    return reader.ReadComponents(loadFrom);
}

// Linux XP2 RVA 0x2a44660
bool IInstance::WriteComponents(::Serialization::OStream & saveTo) const {
    CoreComponentContainerWriter<GameCore::Map::IInstance, 1u, 256u> writer(this);
    return writer.WriteComponents(saveTo);
}

} // namespace GameCore::Map

namespace Hex {

template<class Visitor>
void EnumerateNeighborhood(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    static const int aIndex[6] = {1, 2, 0, 4, 5, 3};
    visit(center);
    for (unsigned ring = 1; ring <= radius; ++ring) {
        for (unsigned side = 0; side < 6; ++side) {
            const auto & translation = HEXVec_i::TRANSLATIONS[side];
            const HEXVec_i cornerOffset(translation.i * static_cast<int>(ring),
                                        translation.j * static_cast<int>(ring));
            const HEXVec_i corner(center.i + cornerOffset.i, center.j + cornerOffset.j,
                                  center.k + cornerOffset.k);
            visit(corner);
            for (unsigned step = 1; step < ring; ++step) {
                const auto & along = HEXVec_i::TRANSLATIONS[aIndex[side]];
                const HEXVec_i offset(along.i * static_cast<int>(step), along.j * static_cast<int>(step));
                const HEXVec_i point(corner.i + offset.i, corner.j + offset.j, corner.k + offset.k);
                visit(point);
            }
        }
    }
}

} // namespace Hex

namespace GameCore::Map {

// Linux XP2 RVA 0x2a44760
int IInstance::GetPlotLatitude(int iX, int iY) const {
    int latitudePercent;
    if (!IsWrapX() && IsWrapY()) {
        latitudePercent = iX * 100 / GetGridWidth();
    } else {
        latitudePercent = iY * 100 / GetGridHeight();
    }
    return (GetTopLatitude() - GetBottomLatitude()) * latitudePercent / 100 + GetBottomLatitude();
}

// Linux XP2 RVA 0x2a447f0
void IInstance::IterateNeighbors(int iX, int iY, uint iRange,
                                 std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    const HEXVec_i center(GameCore::Map::Hexspace::PlotXToX(iX, iY), iY);
    auto visit = [this, &FUNC](const HEXVec_i & hex) {
        const GameCore::PlotCoord location(GameCore::Map::Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        const auto * plot = GetPlot(location);
        if (plot) FUNC(plot);
    };
    ::Hex::EnumerateNeighborhood(center, iRange, visit);
}

// Linux XP2 RVA 0x2a449e0
void IInstance::IterateNeighbors(const GameCore::PlotCoord & kLocation, uint iRange,
                                 std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateNeighbors(kLocation.x, kLocation.y, iRange, FUNC);
}

// Linux XP2 RVA 0x2a44a50
void IInstance::IterateNeighbors(const GameCore::Map::Plot::Instance * pPlot, uint iRange,
                                 std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateNeighbors(pPlot->GetX(), pPlot->GetY(), iRange, FUNC);
}

} // namespace GameCore::Map

namespace Hex {

template<class Visitor>
void EnumerateRing(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    static const int aIndex[6] = {1, 2, 0, 4, 5, 3};
    if (!radius) {
        visit(center);
        return;
    }
    for (unsigned side = 0; side < 6; ++side) {
        const auto & translation = HEXVec_i::TRANSLATIONS[side];
        const HEXVec_i cornerOffset(translation.i * static_cast<int>(radius),
                                    translation.j * static_cast<int>(radius));
        const HEXVec_i corner(center.i + cornerOffset.i, center.j + cornerOffset.j,
                              center.k + cornerOffset.k);
        visit(corner);
        for (unsigned step = 1; step < radius; ++step) {
            const auto & along = HEXVec_i::TRANSLATIONS[aIndex[side]];
            const HEXVec_i offset(along.i * static_cast<int>(step), along.j * static_cast<int>(step));
            const HEXVec_i point(corner.i + offset.i, corner.j + offset.j, corner.k + offset.k);
            visit(point);
        }
    }
}

template<class Visitor>
void EnumerateRingClockwise(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    static const int aIndex[6] = {3, 5, 4, 0, 2, 1};
    if (!radius) {
        visit(center);
        return;
    }
    for (unsigned side = 0; side < 6; ++side) {
        const auto & translation = HEXVec_i::TRANSLATIONS_CLOCKWISE[side];
        const HEXVec_i cornerOffset(translation.i * static_cast<int>(radius),
                                    translation.j * static_cast<int>(radius));
        const HEXVec_i corner(center.i + cornerOffset.i, center.j + cornerOffset.j,
                              center.k + cornerOffset.k);
        visit(corner);
        for (unsigned step = 1; step < radius; ++step) {
            const auto & along = HEXVec_i::TRANSLATIONS_CLOCKWISE[aIndex[side]];
            const HEXVec_i offset(along.i * static_cast<int>(step), along.j * static_cast<int>(step));
            const HEXVec_i point(corner.i + offset.i, corner.j + offset.j, corner.k + offset.k);
            visit(point);
        }
    }
}

} // namespace Hex

namespace GameCore::Map {

// Linux XP2 RVA 0x2a44ad0
void IInstance::IterateRing(int iX, int iY, uint iRange,
                            std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    const HEXVec_i center(GameCore::Map::Hexspace::PlotXToX(iX, iY), iY);
    auto visit = [this, &FUNC](const HEXVec_i & hex) {
        const GameCore::PlotCoord location(GameCore::Map::Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        const auto * plot = GetPlot(location);
        if (plot) FUNC(plot);
    };
    ::Hex::EnumerateRing(center, iRange, visit);
}

// Linux XP2 RVA 0x2a44c90
void IInstance::IterateRing(const GameCore::PlotCoord & kLocation, uint iRange,
                            std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRing(kLocation.x, kLocation.y, iRange, FUNC);
}

// Linux XP2 RVA 0x2a44d00
void IInstance::IterateRing(const GameCore::Map::Plot::Instance * pPlot, uint iRange,
                            std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRing(pPlot->GetX(), pPlot->GetY(), iRange, FUNC);
}

// Linux XP2 RVA 0x2a44d80
void IInstance::IterateRingClockwise(int iX, int iY, uint iRange,
                                     std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    const HEXVec_i center(GameCore::Map::Hexspace::PlotXToX(iX, iY), iY);
    auto visit = [this, &FUNC](const HEXVec_i & hex) {
        const GameCore::PlotCoord location(GameCore::Map::Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        const auto * plot = GetPlot(location);
        if (plot) FUNC(plot);
    };
    ::Hex::EnumerateRingClockwise(center, iRange, visit);
}

// Linux XP2 RVA 0x2a44f40
void IInstance::IterateRingClockwise(const GameCore::PlotCoord & kLocation, uint iRange,
                                     std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRingClockwise(kLocation.x, kLocation.y, iRange, FUNC);
}

// Linux XP2 RVA 0x2a44fb0
void IInstance::IterateRingClockwise(const GameCore::Map::Plot::Instance * pPlot, uint iRange,
                                     std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRingClockwise(pPlot->GetX(), pPlot->GetY(), iRange, FUNC);
}

// Linux XP2 RVA 0x2a45030
void IInstance::IterateEdgeNeighbors(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *, GameCore::DirectionTypes,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    const auto * plot = GetPlot(kLocation);
    if (plot) IterateEdgeNeighbors(plot, eEdge, FUNC);
}

// Linux XP2 RVA 0x2a450a0
void IInstance::IterateEdgeNeighbors(const GameCore::Map::Plot::Instance * pPlot, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *, GameCore::DirectionTypes,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    const auto location = pPlot->GetLocation();
    switch (eEdge) {
    case GameCore::DirectionTypes::DIRECTION_WEST: {
        const auto * other = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_WEST);
        if (other) IterateEdgeNeighbors(other, GameCore::DirectionTypes::DIRECTION_EAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHWEST: {
        const auto * other = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHWEST);
        if (other) IterateEdgeNeighbors(other, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHEAST: {
        const auto * other = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (other) IterateEdgeNeighbors(other, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_EAST: {
        const auto * east = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_EAST);
        const auto * northeast = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (northeast) FUNC(northeast, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::NORTHEAST);
        if (east) FUNC(east, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::SOUTHEAST);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::SOUTHWEST);
        if (northeast) FUNC(northeast, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::NORTHWEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHEAST: {
        const auto * east = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_EAST);
        const auto * southwest = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_SOUTHWEST);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::NORTH);
        if (east) FUNC(east, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::EAST);
        if (southwest) FUNC(southwest, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::SOUTH);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::WEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHWEST: {
        const auto * west = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_WEST);
        const auto * southwest = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_SOUTHWEST);
        if (west) FUNC(west, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::NORTH);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::EAST);
        if (southwest) FUNC(southwest, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::SOUTH);
        if (west) FUNC(west, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::WEST);
        break;
    }
    default:
        return;
    }
}

// Linux XP2 RVA 0x2a453a0
void IInstance::IterateEdgeEndpoints(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    switch (eEdge) {
    case GameCore::DirectionTypes::DIRECTION_WEST: {
        const auto * other = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_WEST);
        if (other) IterateEdgeEndpoints(other->GetLocation(), GameCore::DirectionTypes::DIRECTION_EAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHWEST: {
        const auto * other = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_NORTHWEST);
        if (other) IterateEdgeEndpoints(other->GetLocation(), GameCore::DirectionTypes::DIRECTION_SOUTHEAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHEAST: {
        const auto * other = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (other) IterateEdgeEndpoints(other->GetLocation(), GameCore::DirectionTypes::DIRECTION_SOUTHWEST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_EAST: {
        const auto * firstPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (firstPlot) FUNC(firstPlot, GameCore::Map::EdgeNeighborDir::NORTH);
        const auto * secondPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_SOUTHEAST);
        if (secondPlot) FUNC(secondPlot, GameCore::Map::EdgeNeighborDir::SOUTH);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHEAST: {
        const auto * firstPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_EAST);
        if (firstPlot) FUNC(firstPlot, GameCore::Map::EdgeNeighborDir::NORTHEAST);
        const auto * secondPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_SOUTHWEST);
        if (secondPlot) FUNC(secondPlot, GameCore::Map::EdgeNeighborDir::SOUTHWEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHWEST: {
        const auto * firstPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_SOUTHEAST);
        if (firstPlot) FUNC(firstPlot, GameCore::Map::EdgeNeighborDir::SOUTHEAST);
        const auto * secondPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_WEST);
        if (secondPlot) FUNC(secondPlot, GameCore::Map::EdgeNeighborDir::NORTHWEST);
        break;
    }
    default:
        return;
    }
}

// Linux XP2 RVA 0x2a455f0
void IInstance::IterateEdgeEndpoints(const GameCore::Map::Plot::Instance * pPlot, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    if (pPlot) IterateEdgeEndpoints(pPlot->GetLocation(), eEdge, FUNC);
}

// Linux XP2 RVA 0x2a45670
bool IInstance::FindWater(GameCore::Map::Plot::Instance * pPlot, int iRange, bool bFreshWater) const {
    const int first = -iRange;
    if (bFreshWater) {
        if (first > iRange) return false;
        for (int dx = first; dx <= iRange; ++dx) {
            for (int dy = first; dy <= iRange; ++dy) {
                const auto * plot = GetPlotFromDeltaWithRangeCheck(pPlot->GetLocation(), dx, dy, iRange);
                if (plot && plot->IsFreshWater() && !plot->IsNaturalWonder()) return true;
            }
        }
    } else {
        if (first > iRange) return false;
        for (int dx = first; dx <= iRange; ++dx) {
            for (int dy = first; dy <= iRange; ++dy) {
                const auto * plot = GetPlotFromDeltaWithRangeCheck(pPlot->GetLocation(), dx, dy, iRange);
                if (plot && plot->IsWater()) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a457a0
bool IInstance::FindSecondContinent(GameCore::Map::Plot::Instance * pPlot, int iRange) const {
    const auto continent = pPlot->GetContinentType();
    if (pPlot->IsWater() || continent == GameCore::ContinentTypes::NO_CONTINENT) return false;
    const int first = -iRange;
    if (first > iRange) return false;
    for (int dx = first; dx <= iRange; ++dx) {
        for (int dy = first; dy <= iRange; ++dy) {
            const auto * plot = GetPlotFromDeltaWithRangeCheck(pPlot->GetLocation(), dx, dy, iRange);
            if (plot && !plot->IsWater() && plot->GetContinentType() != continent) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a45890
bool IInstance::AreSameArea(const GameCore::PlotCoord & coord1, const GameCore::PlotCoord & coord2) const {
    const auto * first = GetPlot(coord1);
    const auto * second = GetPlot(coord2);
    const auto * firstArea = first->GetArea();
    const auto * secondArea = second->GetArea();
    return firstArea->GetID() == secondArea->GetID();
}

// Linux XP2 RVA 0x2a458f0
bool IInstance::IsNearContinent(const GameCore::Map::Plot::Instance * pkPlot,
                                GameCore::ContinentTypes eContinent, int iRange) const {
    const int first = -iRange;
    if (first > iRange) return false;
    for (int dx = first; dx <= iRange; ++dx) {
        for (int dy = first; dy <= iRange; ++dy) {
            const auto * plot = GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), dx, dy, iRange);
            if (plot && plot->GetContinentType() == eContinent) return true;
        }
    }
    return false;
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2036a60
int GameCore::Map::IInstance::GetPlotCount() const {
    return m_kConstants.m_iGridSize;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x21436d0
int IInstance::GetGridHeight() const {
    return m_kConstants.m_iGridHeight;
}

// Linux XP2 RVA 0x2a460f0
int IInstance::GetTopLatitude() const {
    return m_kConstants.m_iTopLatitude;
}

// Linux XP2 RVA 0x2a46100
int IInstance::GetBottomLatitude() const {
    return m_kConstants.m_iBottomLatitude;
}

// Linux XP2 RVA 0x2799060
GameCore::MapSizeTypes IInstance::GetMapSize() const {
    return m_kConstants.m_eMapSizeType;
}

// Linux XP2 RVA 0x2004f10
bool IInstance::IsWrapX() const {
    return m_kConstants.m_bWrapX;
}

// Linux XP2 RVA 0x2166e60
bool IInstance::IsWrapY() const {
    return m_kConstants.m_bWrapY;
}

// Linux XP2 RVA 0x2bd7bd0
GameCore::Map::Plot::Instance * IInstance::EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) {
    return EditAdjacentPlot(kLocation.x, kLocation.y, eDirection);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2143670
bool IInstance::IsPlot(int iX, int iY) const {
    return iX >= 0 && iX < GetGridWidth() && iY >= 0 && iY < GetGridHeight();
}

// Linux XP2 RVA 0x27993b0
bool IInstance::IsPlot(const GameCore::PlotCoord & kLocation) const {
    return kLocation.x >= 0 && kLocation.x < GetGridWidth() && kLocation.y >= 0 && kLocation.y < GetGridHeight();
}

// Linux XP2 RVA 0x21436b0
int IInstance::GetPlotIndex(int iX, int iY) const {
    return iX + iY * GetGridWidth();
}

// Linux XP2 RVA 0x20a8e50
int IInstance::GetPlotIndex(const GameCore::PlotCoord & kCoord) const {
    const int row = kCoord.y;
    const int index = row * GetGridWidth();
    return index + kCoord.x;
}

// Linux XP2 RVA 0x2143600
int IInstance::GetPlotIndexFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return IsPlot(x, y) ? GetPlotIndex(x, y) : -1;
}

// Linux XP2 RVA 0x2143560
int IInstance::GetPlotIndexFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return -1;
    return GetPlotIndexFromDelta(kLoc, iDX, iDY);
}

// Linux XP2 RVA 0x21a3ee0
GameCore::PlotCoord IInstance::GetPlotXY(int iIndex) const {
    const int x = iIndex % GetGridWidth();
    const int width = GetGridWidth();
    const int y = iIndex / width;
    return PlotCoord(x, y);
}

// Linux XP2 RVA 0x2d072d0
FGXInt2 IInstance::GetGridDimensions() const {
    return FGXInt2{GetGridWidth(), GetGridHeight()};
}

// Linux XP2 RVA 0x243d0b0
GameCore::Map::Plot::Instance * IInstance::EditPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return EditPlot(x, y);
}

// Linux XP2 RVA 0x2104a50
const GameCore::Map::Plot::Instance * IInstance::GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return GetPlot(x, y);
}

// Linux XP2 RVA 0x242d640
GameCore::Map::Plot::Instance * IInstance::EditPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return nullptr;
    return EditPlotFromDelta(kLoc, iDX, iDY);
}

// Linux XP2 RVA 0x2103f20
const GameCore::Map::Plot::Instance * IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return nullptr;
    return GetPlotFromDelta(kLoc, iDX, iDY);
}

// Linux XP2 RVA 0x2bd7ae0
GameCore::Map::Plot::Instance * IInstance::EditAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) {
    if (eDirection == DirectionTypes::NO_DIRECTION) return EditPlot(iX, iY);
    const int start = Hexspace::PlotXToX(iX, iY);
    const int hx = start + Hexspace::Direction::X(eDirection);
    const int y = iY + Hexspace::Direction::Y(eDirection);
    const int x = Hexspace::XToPlotX(hx, y);
    return EditPlot(x, y);
}

// Linux XP2 RVA 0x1fe6bb0
const GameCore::Map::Plot::Instance * IInstance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return GetPlot(iX, iY);
    const int start = Hexspace::PlotXToX(iX, iY);
    const int hx = start + Hexspace::Direction::X(eDirection);
    const int y = iY + Hexspace::Direction::Y(eDirection);
    const int x = Hexspace::XToPlotX(hx, y);
    return GetPlot(x, y);
}

// Linux XP2 RVA 0x1fe2450
const GameCore::Map::Plot::Instance * IInstance::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    return GetAdjacentPlot(kLocation.x, kLocation.y, eDirection);
}

// Linux XP2 RVA 0x2426a30
GameCore::PlotCoord IInstance::GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return kLocation;
    const int start = Hexspace::PlotXToX(kLocation.x, kLocation.y);
    const int hx = start + Hexspace::Direction::X(eDirection);
    const int y = kLocation.y + Hexspace::Direction::Y(eDirection);
    const int x = Hexspace::XToPlotX(hx, y);
    return PlotCoord{CoordRange(x, GetGridWidth(), IsWrapX()), CoordRange(y, GetGridHeight(), IsWrapY())};
}

// Linux XP2 RVA 0x2d61480
int IInstance::GetAdjacentPlotIndex(int iIndex, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return iIndex;
    auto location = GetPlotXY(iIndex);
    location = GetAdjacentPlotLocation(location, eDirection);
    return GetPlotIndex(location);
}

// Linux XP2 RVA 0x2103f80
const GameCore::Map::Plot::Instance * IInstance::GetPlotAtHex(int iHexX, int iHexY) const {
    return GetPlot(Hexspace::XToPlotX(iHexX, iHexY), iHexY);
}

// Linux XP2 RVA 0x2004e60
int IInstance::GetPlotDistance(int iX1, int iY1, int iX2, int iY2) const {
    int dy = iY2;
    const int start = Hexspace::PlotXToX(iX1, iY1);
    const int dx = Hexspace::PlotXToX(iX2, iY2) - start;
    dy -= iY1;
    const int direct = Hexspace::Distance(dx, dy);
    if (!IsWrapX()) return direct;
    const int width = GetGridWidth();
    const int left = Hexspace::Distance(dx - width, dy);
    const int right = Hexspace::Distance(dx + width, dy);
    return std::min(std::min(right, left), direct);
}

// Linux XP2 RVA 0x2003680
int IInstance::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    return GetPlotDistance(kSource.x, kSource.y, kDest.x, kDest.y);
}

// Linux XP2 RVA 0x21a38c0
int IInstance::GetPlotDistance(int iSourceIndex, int iDestIndex) const {
    const auto source = GetPlotXY(iSourceIndex);
    const auto dest = GetPlotXY(iDestIndex);
    return GetPlotDistance(source.x, source.y, dest.x, dest.y);
}

// Linux XP2 RVA 0x26b0ee0
GameCore::DirectionTypes IInstance::GetDirectionToPlot(int iSourceX, int iSourceY, int iDestX, int iDestY) const {
    const int x1 = Hexspace::PlotXToX(iSourceX, iSourceY);
    const int x2 = Hexspace::PlotXToX(iDestX, iDestY);
    const int dx = WrapCoordDifference(x2 - x1, GetGridWidth(), IsWrapX());
    using D = DirectionTypes;
    const int yDifference = iDestY - iSourceY;
    D direction;
    if (yDifference > 0) direction = dx < 0 ? D::DIRECTION_NORTHWEST : D::DIRECTION_NORTHEAST;
    else if (yDifference != 0) direction = dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
    else if (dx > 0) direction = D::DIRECTION_EAST;
    else direction = dx < 0 ? D::DIRECTION_WEST : D::NO_DIRECTION;
    return direction;
}

// Linux XP2 RVA 0x285f8a0
GameCore::DirectionTypes IInstance::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    const int x1 = Hexspace::PlotXToX(kSource.x, kSource.y);
    const int x2 = Hexspace::PlotXToX(kDest.x, kDest.y);
    const int dx = WrapCoordDifference(x2 - x1, GetGridWidth(), IsWrapX());
    using D = DirectionTypes;
    const int yDifference = kDest.y - kSource.y;
    D direction;
    if (yDifference > 0) direction = dx < 0 ? D::DIRECTION_NORTHWEST : D::DIRECTION_NORTHEAST;
    else if (yDifference != 0) direction = dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
    else if (dx > 0) direction = D::DIRECTION_EAST;
    else direction = dx < 0 ? D::DIRECTION_WEST : D::NO_DIRECTION;
    return direction;
}

// Linux XP2 RVA 0x2d613f0
GameCore::DirectionTypes IInstance::GetDirectionToPlot(int iSource, int iDest) const {
    const auto source = GetPlotXY(iSource);
    const auto dest = GetPlotXY(iDest);
    return GetDirectionToPlot(source, dest);
}

} // namespace GameCore::Map
