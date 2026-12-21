#include "String/BasicT.inl"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2244640
void GameCore::Definition::RandomAgendaCivicTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f71b0
void GameCore::Definition::RandomAgendaCivicTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207eb0
void RandomAgendaCivicTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}

// Linux XP2 RVA 0x2207ed0
void RandomAgendaCivicTag::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
    } else {
        m_CivicType.Empty();
    }
}

// Linux XP2 RVA 0x231d920
void RandomAgendaCivicTag::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22445e0
RandomAgendaCivicTag::RandomAgendaCivicTag() = default;

// Linux XP2 RVA 0x227f170
// Linux XP2 RVA 0x227f1a0
RandomAgendaCivicTag::~RandomAgendaCivicTag() = default;

} // namespace GameCore::Definition
