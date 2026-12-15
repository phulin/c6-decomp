#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22083b0
void RandomAgenda_XP2::SetAgendaTag(const char* agendaTag) {
    m_AgendaTag = agendaTag ? agendaTag : "";
}

// Linux XP2 RVA 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? GameCore::Utilities::MakeHash(agendaType) : 0;
}

// Linux XP2 RVA 0x2244e40
RandomAgenda_XP2::RandomAgenda_XP2() = default;

// Linux XP2 RVA 0x227f310
// Linux XP2 RVA 0x227f350
RandomAgenda_XP2::~RandomAgenda_XP2() = default;

// Linux XP2 RVA 0x231d8c0
void RandomAgenda_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d8f0
const char* RandomAgenda_XP2::GetTypeName() const {
    return m_AgendaType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229c760
    [[nodiscard]] std::int32_t RandomAgenda_XP2::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2244eb0
    void RandomAgenda_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f69a0
    void RandomAgenda_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2244ec0
    void RandomAgenda_XP2::SetIsRequiresReligion(bool requiresReligion) { m_RequiresReligion = requiresReligion; }

    // Linux XP2 RVA 0x229c780
    void RandomAgenda_XP2::SetAgendaReference(const Agenda* agendaReference) { m_AgendaReference = agendaReference; }

    // Linux XP2 RVA 0x229c7b0
    void RandomAgenda_XP2::SetRandomAgendaCollection(RandomAgendaReferenceCollection&& randomAgendaCollection) { m_RandomAgendaCollection = std::move(randomAgendaCollection); }

    // Linux XP2 RVA 0x29fbbf0
    [[nodiscard]] bool RandomAgenda_XP2::IsRequiresReligion() const { return m_RequiresReligion; }

    // Linux XP2 RVA 0x22f6ed0
    [[nodiscard]] std::uint32_t RandomAgenda_XP2::GetTypeHash() const { return m_AgendaTypeHash; }

}
