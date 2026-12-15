#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AiBuildSpecialization : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetIsIncludeDefense(bool includeDefense);
    void SetIsIncludeMilitaryUnits(bool includeMilitaryUnits);
    void SetIsIncludePopulation(bool includePopulation);
    void SetIsIncludeTradeUnits(bool includeTradeUnits);
    void SetPriorityOffset(std::int32_t priorityOffset);
    void SetPriorityReference(const Yield* priorityReference);
    void SetYieldReference(const Yield* yieldReference);

    void SetBuildingYield(const char * buildingYield);
    void SetPrioritizationYield(const char * prioritizationYield);
    void SetSpecializationType(const char * specializationType);
    AiBuildSpecialization();
    virtual ~AiBuildSpecialization();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Yield* priority_reference() const;
    [[nodiscard]] const Yield* yield_reference() const;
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
