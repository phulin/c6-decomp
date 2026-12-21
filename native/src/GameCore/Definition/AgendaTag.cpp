#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/AgendaTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2220ff0
void GameCore::Definition::AgendaTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2282e00
int32 GameCore::Definition::AgendaTag::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22a7940
void GameCore::Definition::AgendaTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22a7e70
uint32 GameCore::Definition::AgendaTag::GetTypeHash() const {
    return m_AgendaTagTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8320
void AgendaTag::SetAgendaTagType(const char * agendaTagType) {
    if (agendaTagType) {
        m_AgendaTagType = agendaTagType;
        m_AgendaTagTypeHash = GameCore::Utilities::MakeHash(agendaTagType);
    } else {
        m_AgendaTagType.Empty();
        m_AgendaTagTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231a9e0
void AgendaTag::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aa10
const char * AgendaTag::GetTypeName() const {
    return m_AgendaTagType.c_str();
}

// Linux XP2 RVA 0x2220fa0
AgendaTag::AgendaTag() = default;

// Linux XP2 RVA 0x22782f0
// Linux XP2 RVA 0x2278320
AgendaTag::~AgendaTag() = default;

// Linux XP2 RVA 0x29fbb00
const AgendaReferenceCollection & AgendaTag::GetRandomAgendaCollection() const {
    return m_RandomAgendaCollection;
}

// Linux XP2 RVA 0x2282e20
void AgendaTag::SetRandomAgendaCollection(AgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}

} // namespace GameCore::Definition
