#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AiBuildSpecialization : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x210ad60
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2221220
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x210ad50
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22a8450
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2221230
    void SetIsIncludeDefense(bool includeDefense) { m_IncludeDefense = includeDefense; }
    // Linux XP2 RVA 0x2221240
    void SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) { m_IncludeMilitaryUnits = includeMilitaryUnits; }
    // Linux XP2 RVA 0x2221250
    void SetIsIncludePopulation(bool includePopulation) { m_IncludePopulation = includePopulation; }
    // Linux XP2 RVA 0x2221260
    void SetIsIncludeTradeUnits(bool includeTradeUnits) { m_IncludeTradeUnits = includeTradeUnits; }
    // Linux XP2 RVA 0x2221270
    void SetPriorityOffset(std::int32_t priorityOffset) { m_PriorityOffset = priorityOffset; }
    // Linux XP2 RVA 0x2282e70
    void SetPriorityReference(const Yield* priorityReference) { m_PriorityReference = priorityReference; }
    // Linux XP2 RVA 0x2282ea0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    void SetBuildingYield(const char * buildingYield);
    void SetPrioritizationYield(const char * prioritizationYield);
    void SetSpecializationType(const char * specializationType);
    AiBuildSpecialization();
    virtual ~AiBuildSpecialization();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Yield* priority_reference() const { return m_PriorityReference; }
    [[nodiscard]] const Yield* yield_reference() const { return m_YieldReference; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_PriorityOffset;  // 0x18
    std::string m_PrioritizationYield;  // 0x20
    std::string m_SpecializationType;  // 0x28
    std::optional<std::string> m_BuildingYield;  // 0x30
    bool m_IncludeDefense;  // 0x40
    bool m_IncludeMilitaryUnits;  // 0x40
    bool m_IncludePopulation;  // 0x40
    bool m_IncludeTradeUnits;  // 0x40
    const Yield* m_PriorityReference;  // 0x48
    const Yield* m_YieldReference;  // 0x50
};

} // namespace GameCore::Definition
