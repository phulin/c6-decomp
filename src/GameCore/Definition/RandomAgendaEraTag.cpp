#include "GameCore/Definition/RandomAgendaEraTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207fb0
void RandomAgendaEraTag::SetAgendaTag(const char* agendaTag) {
    m_AgendaTag = agendaTag ? agendaTag : "";
}

// Linux XP2 RVA 0x2207fd0
void RandomAgendaEraTag::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
}

// Linux XP2 RVA 0x2244650
RandomAgendaEraTag::RandomAgendaEraTag() = default;

// Linux XP2 RVA 0x227f1c0
// Linux XP2 RVA 0x227f1f0
RandomAgendaEraTag::~RandomAgendaEraTag() = default;

// XP2 pending 0x231d950
void RandomAgendaEraTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d950: ret
    */
    xp2::unimplemented(0x231d950);
}

} // namespace GameCore::Definition
