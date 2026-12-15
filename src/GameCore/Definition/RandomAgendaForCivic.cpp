#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22080b0
void RandomAgendaForCivic::SetCivicType(const char* civicType) {
    m_CivicType = civicType ? civicType : "";
    m_CivicTypeHash = civicType ? GameCore::Utilities::MakeHash(civicType) : 0;
}

// Linux XP2 RVA 0x22080f0
void RandomAgendaForCivic::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
}

// Linux XP2 RVA 0x22446c0
RandomAgendaForCivic::RandomAgendaForCivic() = default;

// Linux XP2 RVA 0x227f220
// Linux XP2 RVA 0x227f260
RandomAgendaForCivic::~RandomAgendaForCivic() = default;

// Linux XP2 RVA 0x231d960
void RandomAgendaForCivic::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d990
const char* RandomAgendaForCivic::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229c240
    [[nodiscard]] std::int32_t RandomAgendaForCivic::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2244730
    void RandomAgendaForCivic::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f77d0
    void RandomAgendaForCivic::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22f7d00
    [[nodiscard]] std::uint32_t RandomAgendaForCivic::GetTypeHash() const { return m_CivicTypeHash; }

    // Linux XP2 RVA 0x2244740
    void RandomAgendaForCivic::SetNumAgendas(std::int32_t numAgendas) { m_NumAgendas = numAgendas; }

    // Linux XP2 RVA 0x229c510
    void RandomAgendaForCivic::SetAgendaTagCollection(AgendaTagReferenceCollection&& agendaTagCollection) { m_AgendaTagCollection = std::move(agendaTagCollection); }

    // Linux XP2 RVA 0x229c5d0
    void RandomAgendaForCivic::SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }

    // Linux XP2 RVA 0x229c660
    void RandomAgendaForCivic::SetVisibilityReference(const Visibility* visibilityReference) { m_VisibilityReference = visibilityReference; }

    // Linux XP2 RVA 0x2b02780
    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& RandomAgendaForCivic::GetAgendaTagCollection() const { return m_AgendaTagCollection; }

    // Linux XP2 RVA 0x2b02760
    [[nodiscard]] const Civic* RandomAgendaForCivic::GetCivicReference() const { return m_CivicReference; }

    // Linux XP2 RVA 0x2b02790
    [[nodiscard]] const Visibility* RandomAgendaForCivic::GetVisibilityReference() const { return m_VisibilityReference; }

    // Linux XP2 RVA 0x2b02770
    [[nodiscard]] std::int32_t RandomAgendaForCivic::GetNumAgendas() const { return m_NumAgendas; }

}
