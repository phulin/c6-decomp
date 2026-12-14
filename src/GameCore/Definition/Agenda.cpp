#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x210b400
int32_t Agenda::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x214f8a0
const char* Agenda::GetOperationList() const {
    return m_OperationList ? m_OperationList->c_str() : nullptr;
}

// Linux XP2 RVA 0x21e7f80
void Agenda::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? GameCore::Utilities::MakeHash(agendaType) : 0;
}

// Linux XP2 RVA 0x21e7fc0
void Agenda::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7fe0
void Agenda::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21e8000
void Agenda::SetOperationList(const char* operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.reset();
}

// Linux XP2 RVA 0x2220790
Agenda::Agenda() = default;

// Linux XP2 RVA 0x2220850
void Agenda::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2278180
// Linux XP2 RVA 0x22781f0
Agenda::~Agenda() = default;

// Linux XP2 RVA 0x2282510
void Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    m_FirstExclusions = std::move(firstExclusions);
}

// Linux XP2 RVA 0x231a990
void Agenda::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231a9c0
const char* Agenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x26ae8e0
const char* Agenda::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
