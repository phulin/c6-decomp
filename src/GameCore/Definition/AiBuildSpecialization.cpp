#include "GameCore/Definition/AiBuildSpecialization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char* buildingYield) {
    if (buildingYield) m_BuildingYield = buildingYield;
    else m_BuildingYield.reset();
}

// Linux XP2 RVA 0x21e8570
void AiBuildSpecialization::SetPrioritizationYield(const char* prioritizationYield) {
    m_PrioritizationYield = prioritizationYield ? prioritizationYield : "";
}

// Linux XP2 RVA 0x21e8590
void AiBuildSpecialization::SetSpecializationType(const char* specializationType) {
    m_SpecializationType = specializationType ? specializationType : "";
}

// Linux XP2 RVA 0x22211a0
AiBuildSpecialization::AiBuildSpecialization() = default;

// Linux XP2 RVA 0x2278390
// Linux XP2 RVA 0x22783d0
AiBuildSpecialization::~AiBuildSpecialization() = default;

// Linux XP2 RVA 0x231aa50
void AiBuildSpecialization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210ad60
    [[nodiscard]] std::int32_t AiBuildSpecialization::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2221220
    void AiBuildSpecialization::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x210ad50
    [[nodiscard]] std::uint32_t AiBuildSpecialization::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22a8450
    void AiBuildSpecialization::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2221230
    void AiBuildSpecialization::SetIsIncludeDefense(bool includeDefense) { m_IncludeDefense = includeDefense; }

    // Linux XP2 RVA 0x2221240
    void AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) { m_IncludeMilitaryUnits = includeMilitaryUnits; }

    // Linux XP2 RVA 0x2221250
    void AiBuildSpecialization::SetIsIncludePopulation(bool includePopulation) { m_IncludePopulation = includePopulation; }

    // Linux XP2 RVA 0x2221260
    void AiBuildSpecialization::SetIsIncludeTradeUnits(bool includeTradeUnits) { m_IncludeTradeUnits = includeTradeUnits; }

    // Linux XP2 RVA 0x2221270
    void AiBuildSpecialization::SetPriorityOffset(std::int32_t priorityOffset) { m_PriorityOffset = priorityOffset; }

    // Linux XP2 RVA 0x2282e70
    void AiBuildSpecialization::SetPriorityReference(const Yield* priorityReference) { m_PriorityReference = priorityReference; }

    // Linux XP2 RVA 0x2282ea0
    void AiBuildSpecialization::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    [[nodiscard]] const Yield* AiBuildSpecialization::priority_reference() const { return m_PriorityReference; }

    [[nodiscard]] const Yield* AiBuildSpecialization::yield_reference() const { return m_YieldReference; }

}
