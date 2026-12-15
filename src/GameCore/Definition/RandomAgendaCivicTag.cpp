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

// Linux XP2 RVA 0x231d920
void RandomAgendaCivicTag::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2244640
    void RandomAgendaCivicTag::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f71b0
    void RandomAgendaCivicTag::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
