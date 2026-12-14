#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitRetreat_XP1 : public IProperties {
public:
    std::string m_UnitRetreatType{};
    std::uint32_t m_UnitRetreatTypeHash{};
    std::string m_UnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2276d30
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2316a60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::optional<std::string> m_BuildingType{};
    std::optional<std::string> m_ImprovementType{};

    // Linux XP2 RVA 0x28e1360
    [[nodiscard]] const char* GetBuildingType() const { return m_BuildingType ? m_BuildingType->c_str() : nullptr; }
    // Linux XP2 RVA 0x28e13c0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType ? m_ImprovementType->c_str() : nullptr; }

    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x28e13b0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x28e1410
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x28e05a0
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

    void SetBuildingType(const char * buildingType);
    void SetImprovementType(const char * improvementType);
    void SetUnitRetreatType(const char * unitRetreatType);
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2276ca0
    static void Construct();
    // XP2 declaration 0x22819e0
    // XP2 declaration 0x2281a20
    void Destruct();
    // XP2 declaration 0x231f200
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
