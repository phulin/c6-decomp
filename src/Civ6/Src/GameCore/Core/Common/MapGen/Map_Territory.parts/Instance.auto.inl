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
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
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

namespace GameCore::Map {
inline const GameCore::PlotCoord & Territory::Instance::GetCentroid() const {
    return m_kCentroid;
}
}
