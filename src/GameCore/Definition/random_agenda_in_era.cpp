#include "GameCore/Definition/random_agenda_in_era.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208230
void RandomAgendaInEra::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? c6::initialization::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2208270
void RandomAgendaInEra::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
}

// Linux XP2 RVA 0x2244a80
RandomAgendaInEra::RandomAgendaInEra() = default;

// Linux XP2 RVA 0x227f2b0
// Linux XP2 RVA 0x227f2f0
RandomAgendaInEra::~RandomAgendaInEra() = default;

// Linux XP2 RVA 0x231d9a0
void RandomAgendaInEra::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d9d0
const char* RandomAgendaInEra::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
