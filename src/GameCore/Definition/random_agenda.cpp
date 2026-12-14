#include "GameCore/Definition/random_agenda.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207d80
void RandomAgenda::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? c6::initialization::MakeHash(agendaType) : 0;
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
