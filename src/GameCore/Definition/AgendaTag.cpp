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
