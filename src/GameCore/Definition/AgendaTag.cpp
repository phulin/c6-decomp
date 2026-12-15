#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8320
void AgendaTag::SetAgendaTagType(const char* agendaTagType) {
    m_AgendaTagType = agendaTagType ? agendaTagType : "";
    m_AgendaTagTypeHash = agendaTagType ? GameCore::Utilities::MakeHash(agendaTagType) : 0;
}

// Linux XP2 RVA 0x2220fa0
AgendaTag::AgendaTag() = default;

// Linux XP2 RVA 0x22782f0
// Linux XP2 RVA 0x2278320
AgendaTag::~AgendaTag() = default;

// Linux XP2 RVA 0x231a9e0
void AgendaTag::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aa10
const char* AgendaTag::GetTypeName() const {
    return m_AgendaTagType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282e00
    [[nodiscard]] std::int32_t AgendaTag::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2220ff0
    void AgendaTag::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a7940
    void AgendaTag::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22a7e70
    [[nodiscard]] std::uint32_t AgendaTag::GetTypeHash() const { return m_AgendaTagTypeHash; }

    // Linux XP2 RVA 0x2282e20
    void AgendaTag::SetRandomAgendaCollection(AgendaReferenceCollection&& randomAgendaCollection) { m_RandomAgendaCollection = std::move(randomAgendaCollection); }

    // Linux XP2 RVA 0x29fbb00
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& AgendaTag::GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }

}
