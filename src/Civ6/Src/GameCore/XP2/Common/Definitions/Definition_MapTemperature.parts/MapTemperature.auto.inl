#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MapTemperature.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::MapTemperature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MapTemperature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MapTemperature::GetTypeHash() const {
    return m_MapTemperatureTypeHash;
}
namespace GameCore::Definition {
inline void MapTemperature::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetMapTemperatureType(const char * mapTemperatureType) {
    if (mapTemperatureType) {
        m_MapTemperatureType = mapTemperatureType;
        m_MapTemperatureTypeHash = GameCore::Utilities::MakeHash(mapTemperatureType);
    } else {
        m_MapTemperatureType.Empty();
        m_MapTemperatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MapTemperature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<float> MapTemperature::GetAverageStartingTemperature() const {
    return m_AverageStartingTemperature;
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetAverageStartingTemperature(const GameCore::Optional<float> & averageStartingTemperature) {
    m_AverageStartingTemperature = averageStartingTemperature;
}
}
namespace GameCore::Definition {
inline void MapTemperature::SetScale(const GameCore::Optional<float> & scale) {
    m_Scale = scale;
}
}
