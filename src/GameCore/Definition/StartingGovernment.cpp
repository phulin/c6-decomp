#include "GameCore/Definition/StartingGovernment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218aa0
void StartingGovernment::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x2218ac0
void StartingGovernment::SetGovernment(const char* government) {
    m_Government = government ? government : "";
}

// Linux XP2 RVA 0x226fce0
StartingGovernment::StartingGovernment() = default;

// Linux XP2 RVA 0x2280780
// Linux XP2 RVA 0x22807b0
StartingGovernment::~StartingGovernment() = default;

// Linux XP2 RVA 0x231e6e0
void StartingGovernment::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2291e70
    [[nodiscard]] std::int32_t StartingGovernment::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226fd40
    void StartingGovernment::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2308230
    void StartingGovernment::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226fd50
    void StartingGovernment::SetIsChange(bool change) { m_Change = change; }

    // Linux XP2 RVA 0x23212f0
    void StartingGovernment::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2321320
    void StartingGovernment::SetGovernmentReference(const Government* governmentReference) { m_GovernmentReference = governmentReference; }

    // Linux XP2 RVA 0x2b2c4a0
    [[nodiscard]] const Government* StartingGovernment::GetGovernmentReference() const { return m_GovernmentReference; }

    // Linux XP2 RVA 0x2b2c4b0
    [[nodiscard]] bool StartingGovernment::IsChange() const { return m_Change; }

}
