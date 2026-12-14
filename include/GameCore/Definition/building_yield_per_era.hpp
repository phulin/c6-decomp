#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_YieldPerEra : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2287130
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2228390
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b3a20
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22283a0
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c3a0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c3c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x289c3b0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    void SetBuildingType(const char * buildingType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2228330
    static void Construct();
    // XP2 declaration 0x2279820
    // XP2 declaration 0x2279850
    void Destruct();
    // XP2 declaration 0x231b110
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
