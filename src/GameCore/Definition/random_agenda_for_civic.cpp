#include "GameCore/Definition/random_agenda_for_civic.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22080b0
void RandomAgendaForCivic::SetCivicType(const char* civicType) {
    m_CivicType = civicType ? civicType : "";
    m_CivicTypeHash = civicType ? c6::initialization::MakeHash(civicType) : 0;
}

// Linux XP2 RVA 0x22080f0
void RandomAgendaForCivic::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
}

// Linux XP2 RVA 0x22446c0
RandomAgendaForCivic::RandomAgendaForCivic() = default;

// Linux XP2 RVA 0x227f220
// Linux XP2 RVA 0x227f260
RandomAgendaForCivic::~RandomAgendaForCivic() = default;

// Linux XP2 RVA 0x231d960
void RandomAgendaForCivic::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d990
const char* RandomAgendaForCivic::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition
