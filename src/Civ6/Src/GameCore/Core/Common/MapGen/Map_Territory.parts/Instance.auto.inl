#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
