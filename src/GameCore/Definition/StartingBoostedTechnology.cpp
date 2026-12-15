#include "GameCore/Definition/StartingBoostedTechnology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218640
void StartingBoostedTechnology::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x2218660
void StartingBoostedTechnology::SetTechnology(const char* technology) {
    m_Technology = technology ? technology : "";
}

// Linux XP2 RVA 0x226f350
StartingBoostedTechnology::StartingBoostedTechnology() = default;

// Linux XP2 RVA 0x2280680
// Linux XP2 RVA 0x22806b0
StartingBoostedTechnology::~StartingBoostedTechnology() = default;

// Linux XP2 RVA 0x231e650
void StartingBoostedTechnology::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22921f0
    [[nodiscard]] std::int32_t StartingBoostedTechnology::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226f3b0
    void StartingBoostedTechnology::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2307930
    void StartingBoostedTechnology::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2321170
    void StartingBoostedTechnology::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x23211a0
    void StartingBoostedTechnology::SetTechnologyReference(const Technology* technologyReference) { m_TechnologyReference = technologyReference; }

    // Linux XP2 RVA 0x2b2c580
    [[nodiscard]] const Technology* StartingBoostedTechnology::GetTechnologyReference() const { return m_TechnologyReference; }

}
