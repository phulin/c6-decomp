#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include <cstdlib>
#include <algorithm>
#include "GameCore/Map/IInstance.hpp"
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

// Linux XP2 RVA 0x2036a60
int GameCore::Map::IInstance::GetPlotCount() const {
    return m_kConstants.m_iGridSize;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2004f20
int IInstance::GetGridWidth() const {
    return m_kConstants.m_iGridWidth;
}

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
    const int wrapped = left <= right ? left : right;
    return direct <= wrapped ? direct : wrapped;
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
    else if (yDifference < 0) direction = dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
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
    else if (yDifference < 0) direction = dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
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
