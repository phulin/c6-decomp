#include "GameCore/Definition/RandomAgendaCivicTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207eb0
void RandomAgendaCivicTag::SetAgendaTag(const char* agendaTag) {
    m_AgendaTag = agendaTag ? agendaTag : "";
}

// Linux XP2 RVA 0x2207ed0
void RandomAgendaCivicTag::SetCivicType(const char* civicType) {
    m_CivicType = civicType ? civicType : "";
}

// Linux XP2 RVA 0x22445e0
RandomAgendaCivicTag::RandomAgendaCivicTag() = default;

// Linux XP2 RVA 0x227f170
// Linux XP2 RVA 0x227f1a0
RandomAgendaCivicTag::~RandomAgendaCivicTag() = default;

// XP2 pending 0x231d920
void RandomAgendaCivicTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d920: ret
    */
    xp2::unimplemented(0x231d920);
}

} // namespace GameCore::Definition
