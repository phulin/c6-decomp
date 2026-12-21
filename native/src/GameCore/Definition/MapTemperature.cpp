#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/MapTemperature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223e960
void GameCore::Definition::MapTemperature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e5450
void GameCore::Definition::MapTemperature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e5980
uint32 GameCore::Definition::MapTemperature::GetTypeHash() const {
    return m_MapTemperatureTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22021f0
void MapTemperature::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2202210
void MapTemperature::SetMapTemperatureType(const char * mapTemperatureType) {
    if (mapTemperatureType) {
        m_MapTemperatureType = mapTemperatureType;
        m_MapTemperatureTypeHash = GameCore::Utilities::MakeHash(mapTemperatureType);
    } else {
        m_MapTemperatureType.Empty();
        m_MapTemperatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2202250
void MapTemperature::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231cea0
void MapTemperature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ced0
const char * MapTemperature::GetTypeName() const {
    return m_MapTemperatureType.c_str();
}

// Linux XP2 RVA 0x223e8d0
MapTemperature::MapTemperature() = default;

// Linux XP2 RVA 0x227de30
// Linux XP2 RVA 0x227de70
MapTemperature::~MapTemperature() = default;

// Linux XP2 RVA 0x2973ec0
GameCore::Optional<float> MapTemperature::GetAverageStartingTemperature() const {
    return m_AverageStartingTemperature;
}

// Linux XP2 RVA 0x223e970
void MapTemperature::SetAverageStartingTemperature(const GameCore::Optional<float> & averageStartingTemperature) {
    m_AverageStartingTemperature = averageStartingTemperature;
}

// Linux XP2 RVA 0x223e980
void MapTemperature::SetScale(const GameCore::Optional<float> & scale) {
    m_Scale = scale;
}

} // namespace GameCore::Definition
