#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class MapTemperature : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::optional<float> GetAverageStartingTemperature() const;
    void SetAverageStartingTemperature(const std::optional<float>& averageStartingTemperature);
    void SetScale(const std::optional<float>& scale);

    void SetDescription(const char * description);
    void SetMapTemperatureType(const char * mapTemperatureType);
    void SetName(const char * name);
    MapTemperature();
    virtual ~MapTemperature();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
