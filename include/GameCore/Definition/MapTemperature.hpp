#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class MapTemperature : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x223e960
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e5450
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22e5980
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MapTemperatureTypeHash; }
    // Linux XP2 RVA 0x2973ec0
    [[nodiscard]] std::optional<float> GetAverageStartingTemperature() const { return m_AverageStartingTemperature; }
    // Linux XP2 RVA 0x223e970
    void SetAverageStartingTemperature(const std::optional<float>& averageStartingTemperature) { m_AverageStartingTemperature = averageStartingTemperature; }
    // Linux XP2 RVA 0x223e980
    void SetScale(const std::optional<float>& scale) { m_Scale = scale; }

    // XP2 declaration 0x22021f0
    void SetDescription(const char * description);
    // XP2 declaration 0x2202210
    void SetMapTemperatureType(const char * mapTemperatureType);
    // XP2 declaration 0x2202250
    void SetName(const char * name);
    MapTemperature();
    virtual ~MapTemperature();
    // XP2 declaration 0x231cea0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ced0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MapTemperatureTypeHash;  // 0x18
    std::optional<float> m_AverageStartingTemperature;  // 0x1c
    std::optional<float> m_Scale;  // 0x24
    std::string m_Description;  // 0x30
    std::string m_MapTemperatureType;  // 0x38
    std::string m_Name;  // 0x40
};

} // namespace GameCore::Definition
