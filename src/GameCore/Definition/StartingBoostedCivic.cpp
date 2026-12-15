#include "GameCore/Definition/StartingBoostedCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218540
void StartingBoostedCivic::SetCivic(const char* civic) {
    m_Civic = civic ? civic : "";
}

// Linux XP2 RVA 0x2218560
void StartingBoostedCivic::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x226f0e0
StartingBoostedCivic::StartingBoostedCivic() = default;

// Linux XP2 RVA 0x2280630
// Linux XP2 RVA 0x2280660
StartingBoostedCivic::~StartingBoostedCivic() = default;

// Linux XP2 RVA 0x231e620
void StartingBoostedCivic::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2291740
    [[nodiscard]] std::int32_t StartingBoostedCivic::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226f140
    void StartingBoostedCivic::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2307630
    void StartingBoostedCivic::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2321110
    void StartingBoostedCivic::SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }

    // Linux XP2 RVA 0x2321140
    void StartingBoostedCivic::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2b2c540
    [[nodiscard]] const Civic* StartingBoostedCivic::GetCivicReference() const { return m_CivicReference; }

}
