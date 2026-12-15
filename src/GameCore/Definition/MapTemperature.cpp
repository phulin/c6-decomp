#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22021f0
void MapTemperature::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2202210
void MapTemperature::SetMapTemperatureType(const char* mapTemperatureType) {
    m_MapTemperatureType = mapTemperatureType ? mapTemperatureType : "";
    m_MapTemperatureTypeHash = mapTemperatureType ? GameCore::Utilities::MakeHash(mapTemperatureType) : 0;
}

// Linux XP2 RVA 0x2202250
void MapTemperature::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223e8d0
MapTemperature::MapTemperature() = default;

// Linux XP2 RVA 0x227de30
// Linux XP2 RVA 0x227de70
MapTemperature::~MapTemperature() = default;

// Linux XP2 RVA 0x231cea0
void MapTemperature::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ced0
const char* MapTemperature::GetTypeName() const {
    return m_MapTemperatureType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223e960
    void MapTemperature::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e5450
    void MapTemperature::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22e5980
    [[nodiscard]] std::uint32_t MapTemperature::GetTypeHash() const { return m_MapTemperatureTypeHash; }

    // Linux XP2 RVA 0x2973ec0
    [[nodiscard]] std::optional<float> MapTemperature::GetAverageStartingTemperature() const { return m_AverageStartingTemperature; }

    // Linux XP2 RVA 0x223e970
    void MapTemperature::SetAverageStartingTemperature(const std::optional<float>& averageStartingTemperature) { m_AverageStartingTemperature = averageStartingTemperature; }

    // Linux XP2 RVA 0x223e980
    void MapTemperature::SetScale(const std::optional<float>& scale) { m_Scale = scale; }

}
