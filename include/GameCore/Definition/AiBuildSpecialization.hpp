#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AiBuildSpecialization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x210ad50
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x210ad60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21e8510
    void SetBuildingYield(const char * buildingYield);
    // XP2 declaration 0x21e8570
    void SetPrioritizationYield(const char * prioritizationYield);
    // XP2 declaration 0x21e8590
    void SetSpecializationType(const char * specializationType);
    // XP2 declaration 0x22211a0
    AiBuildSpecialization();
    // XP2 declaration 0x2221220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221230
    void SetIsIncludeDefense(bool includeDefense);
    // XP2 declaration 0x2221240
    void SetIsIncludeMilitaryUnits(bool includeMilitaryUnits);
    // XP2 declaration 0x2221250
    void SetIsIncludePopulation(bool includePopulation);
    // XP2 declaration 0x2221260
    void SetIsIncludeTradeUnits(bool includeTradeUnits);
    // XP2 declaration 0x2221270
    void SetPriorityOffset(int32_t priorityOffset);
    // XP2 declaration 0x2278390
    // XP2 declaration 0x22783d0
    virtual ~AiBuildSpecialization();
    // XP2 declaration 0x2282e70
    void SetPriorityReference(const GameCore::Definition::Yield * priorityReference);
    // XP2 declaration 0x2282ea0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22a8450
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231aa50
    void ResolveProperties(Database::IDatabaseQuery1 * db);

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
