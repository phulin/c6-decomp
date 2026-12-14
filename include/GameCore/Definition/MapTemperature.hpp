#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class MapTemperature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22021f0
    void SetDescription(const char * description);
    // XP2 declaration 0x2202210
    void SetMapTemperatureType(const char * mapTemperatureType);
    // XP2 declaration 0x2202250
    void SetName(const char * name);
    // XP2 declaration 0x223e8d0
    MapTemperature();
    // XP2 declaration 0x223e960
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223e970
    // DWARF: void SetAverageStartingTemperature(const GameCore::Optional<float> & averageStartingTemperature);
    void SetAverageStartingTemperature(const xp2::Type<"GameCore::Optional<float>"> & averageStartingTemperature);
    // XP2 declaration 0x223e980
    // DWARF: void SetScale(const GameCore::Optional<float> & scale);
    void SetScale(const xp2::Type<"GameCore::Optional<float>"> & scale);
    // XP2 declaration 0x227de30
    // XP2 declaration 0x227de70
    virtual ~MapTemperature();
    // XP2 declaration 0x22e5450
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e5980
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231cea0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ced0
    const char * GetTypeName() const;
    // XP2 declaration 0x2973ec0
    // DWARF: GameCore::Optional<float> GetAverageStartingTemperature() const;
    xp2::Type<"GameCore::Optional<float>"> GetAverageStartingTemperature() const;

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
