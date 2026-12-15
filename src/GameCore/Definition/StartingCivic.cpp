#include "GameCore/Definition/StartingCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189a0
void StartingCivic::SetCivic(const char* civic) {
    m_Civic = civic ? civic : "";
}

// Linux XP2 RVA 0x22189c0
void StartingCivic::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x226fa70
StartingCivic::StartingCivic() = default;

// Linux XP2 RVA 0x2280730
// Linux XP2 RVA 0x2280760
StartingCivic::~StartingCivic() = default;

// Linux XP2 RVA 0x231e6b0
void StartingCivic::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22892e0
    [[nodiscard]] std::int32_t StartingCivic::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226fad0
    void StartingCivic::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2307f30
    void StartingCivic::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2321290
    void StartingCivic::SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }

    // Linux XP2 RVA 0x23212c0
    void StartingCivic::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2b2c4f0
    [[nodiscard]] const Civic* StartingCivic::GetCivicReference() const { return m_CivicReference; }

}
