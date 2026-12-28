#pragma once
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Instance.inl"
inline bool GameCore::Map::Territory::Instance::IsLake() const {
    return m_bIsLake;
}
inline bool GameCore::Map::Territory::Instance::IsSea() const {
    return m_bIsSea;
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Boundaries & Territory::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
namespace GameCore::Map {
inline const Localization::String & Territory::Instance::GetName() const {
    return m_szName;
}
}
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
inline int GameCore::Map::Territory::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}
inline int GameCore::Map::Territory::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}
inline int GameCore::Map::Territory::Instance::GetTotalFeatures() const {
    return m_iFeatureCount;
}
namespace GameCore::Map::Territory {
inline void Instance::Uninitialize() { Reset(); }
}
namespace GameCore::Map::Territory {
inline int Instance::GetMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return top <= bottom ? bottom : top;
}
}
namespace GameCore::Map::Territory {
inline int Instance::GetMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(bottom, top);
}
}
namespace GameCore::Map {
inline const GameCore::PlotCoord & Territory::Instance::GetCentroid() const {
    return m_kCentroid;
}
}
namespace GameCore::Map::Territory {
inline void Instance::GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const {
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const int iGridHeight = map.GetGridHeight();
    const bool bVertical = !map.IsWrapX() && map.IsWrapY();
    const int iTopEdge = bVertical ? m_Boundaries.m_iEastEdge : m_Boundaries.m_iNorthEdge;
    const int iBottomEdge = bVertical ? m_Boundaries.m_iWestEdge : m_Boundaries.m_iSouthEdge;
    int iTopPercent = iTopEdge * 100;
    int iBottomPercent = iBottomEdge * 100;
    iTopPercent /= iGridHeight;
    iBottomPercent /= iGridHeight;
    const int iTopMapLatitude = map.GetTopLatitude();
    const int iBottomMapLatitude = map.GetBottomLatitude();
    const int iLatitudeRange = iTopMapLatitude - iBottomMapLatitude;
    const int iTopValue = iBottomMapLatitude + iTopPercent * iLatitudeRange / 100;
    const int iBottomValue = iBottomMapLatitude + iBottomPercent * iLatitudeRange / 100;
    const int iTopAbsLatitude = iTopValue < 0 ? -iTopValue : iTopValue;
    const int iBottomAbsLatitude = iBottomValue < 0 ? -iBottomValue : iBottomValue;
    if (piTopLatitude) *piTopLatitude = iTopAbsLatitude;
    if (piBottomLatitude) *piBottomLatitude = iBottomAbsLatitude;
}
}
