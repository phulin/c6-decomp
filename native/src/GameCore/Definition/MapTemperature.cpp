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
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2202210
void MapTemperature::SetMapTemperatureType(const char * mapTemperatureType) {
    m_MapTemperatureType = mapTemperatureType ? mapTemperatureType : "";
    m_MapTemperatureTypeHash = mapTemperatureType ? GameCore::Utilities::MakeHash(mapTemperatureType) : 0;
}

// Linux XP2 RVA 0x2202250
void MapTemperature::SetName(const char * name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x231cea0
void MapTemperature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ced0
const char * MapTemperature::GetTypeName() const {
    return m_MapTemperatureType.c_str();
}

} // namespace GameCore::Definition
