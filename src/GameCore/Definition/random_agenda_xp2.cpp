#include "GameCore/Definition/random_agenda_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22083b0
void RandomAgenda_XP2::SetAgendaTag(const char* agendaTag) {
    m_AgendaTag = agendaTag ? agendaTag : "";
}

// Linux XP2 RVA 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? c6::initialization::MakeHash(agendaType) : 0;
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
