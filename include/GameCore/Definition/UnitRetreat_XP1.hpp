#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitRetreat_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitRetreatTypeHash{};
    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_ImprovementTypeHash{};
    std::string m_UnitRetreatType{};
    std::string m_UnitType{};
    std::optional<std::string> m_BuildingType{};
    std::optional<std::string> m_ImprovementType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetBuildingType() const;
    [[nodiscard]] const char* GetImprovementType() const;

    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const;
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const;
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const;

    void SetBuildingType(const char * buildingType);
    void SetImprovementType(const char * improvementType);
    void SetUnitRetreatType(const char * unitRetreatType);
    void SetUnitType(const char * unitType);
    UnitRetreat_XP1();
    ~UnitRetreat_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
