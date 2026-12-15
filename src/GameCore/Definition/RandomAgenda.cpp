#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207d80
void RandomAgenda::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? GameCore::Utilities::MakeHash(agendaType) : 0;
}

// Linux XP2 RVA 0x2244340
RandomAgenda::RandomAgenda() = default;

// Linux XP2 RVA 0x227f0f0
// Linux XP2 RVA 0x227f120
RandomAgenda::~RandomAgenda() = default;

// Linux XP2 RVA 0x231d880
void RandomAgenda::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d8b0
const char* RandomAgenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282650
    [[nodiscard]] std::int32_t RandomAgenda::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2244390
    void RandomAgenda::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f6170
    void RandomAgenda::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22f66a0
    [[nodiscard]] std::uint32_t RandomAgenda::GetTypeHash() const { return m_AgendaTypeHash; }

    // Linux XP2 RVA 0x22443a0
    void RandomAgenda::SetGameLimit(std::int32_t gameLimit) { m_GameLimit = gameLimit; }

    // Linux XP2 RVA 0x229bee0
    void RandomAgenda::SetAgendaReference(const Agenda* agendaReference) { m_AgendaReference = agendaReference; }

    // Linux XP2 RVA 0x229c170
    void RandomAgenda::SetLeaderCollection(LeaderReferenceCollection&& leaderCollection) { m_LeaderCollection = std::move(leaderCollection); }

    // Linux XP2 RVA 0x29fbc80
    [[nodiscard]] const Agenda* RandomAgenda::GetAgendaReference() const { return m_AgendaReference; }

    // Linux XP2 RVA 0x29fbbe0
    [[nodiscard]] std::uint32_t RandomAgenda::GetAgendaTypeHash() const { return m_AgendaTypeHash; }

    // Linux XP2 RVA 0x29fbce0
    [[nodiscard]] std::uint32_t RandomAgenda::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x29fbb60
    [[nodiscard]] std::int32_t RandomAgenda::GetGameLimit() const { return m_GameLimit; }

}
