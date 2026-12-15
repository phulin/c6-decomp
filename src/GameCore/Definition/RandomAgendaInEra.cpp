#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208230
void RandomAgendaInEra::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2208270
void RandomAgendaInEra::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
}

// Linux XP2 RVA 0x2244a80
RandomAgendaInEra::RandomAgendaInEra() = default;

// Linux XP2 RVA 0x227f2b0
// Linux XP2 RVA 0x227f2f0
RandomAgendaInEra::~RandomAgendaInEra() = default;

// Linux XP2 RVA 0x231d9a0
void RandomAgendaInEra::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d9d0
const char* RandomAgendaInEra::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229c6a0
    [[nodiscard]] std::int32_t RandomAgendaInEra::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2244af0
    void RandomAgendaInEra::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f8000
    void RandomAgendaInEra::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22f8530
    [[nodiscard]] std::uint32_t RandomAgendaInEra::GetTypeHash() const { return m_EraTypeHash; }

    // Linux XP2 RVA 0x2244b00
    void RandomAgendaInEra::SetNumAgendas(std::int32_t numAgendas) { m_NumAgendas = numAgendas; }

    // Linux XP2 RVA 0x229c6c0
    void RandomAgendaInEra::SetAgendaTagCollection(AgendaTagReferenceCollection&& agendaTagCollection) { m_AgendaTagCollection = std::move(agendaTagCollection); }

    // Linux XP2 RVA 0x229c6f0
    void RandomAgendaInEra::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x229c720
    void RandomAgendaInEra::SetVisibilityReference(const Visibility* visibilityReference) { m_VisibilityReference = visibilityReference; }

    // Linux XP2 RVA 0x29fba30
    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& RandomAgendaInEra::GetAgendaTagCollection() const { return m_AgendaTagCollection; }

    // Linux XP2 RVA 0x29fba10
    [[nodiscard]] const Era* RandomAgendaInEra::GetEraReference() const { return m_EraReference; }

    // Linux XP2 RVA 0x29fba40
    [[nodiscard]] const Visibility* RandomAgendaInEra::GetVisibilityReference() const { return m_VisibilityReference; }

    // Linux XP2 RVA 0x29fba20
    [[nodiscard]] std::int32_t RandomAgendaInEra::GetNumAgendas() const { return m_NumAgendas; }

}
