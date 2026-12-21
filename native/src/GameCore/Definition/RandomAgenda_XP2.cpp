#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2244eb0
void GameCore::Definition::RandomAgenda_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2244ec0
void GameCore::Definition::RandomAgenda_XP2::SetIsRequiresReligion(bool requiresReligion) {
    this->m_RequiresReligion = requiresReligion;
}

// Linux XP2 RVA 0x229c760
int32 GameCore::Definition::RandomAgenda_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f69a0
void GameCore::Definition::RandomAgenda_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f6ed0
uint32 GameCore::Definition::RandomAgenda_XP2::GetTypeHash() const {
    return m_AgendaTypeHash;
}

// Linux XP2 RVA 0x29fbbf0
bool GameCore::Definition::RandomAgenda_XP2::IsRequiresReligion() const {
    return m_RequiresReligion;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22083b0
void RandomAgenda_XP2::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}

// Linux XP2 RVA 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}

// Linux XP2 RVA 0x229c780
void RandomAgenda_XP2::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) { m_AgendaReference = agendaReference; }

// Linux XP2 RVA 0x231d8c0
void RandomAgenda_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d8f0
const char * RandomAgenda_XP2::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x2244e40
RandomAgenda_XP2::RandomAgenda_XP2() = default;

// Linux XP2 RVA 0x227f310
// Linux XP2 RVA 0x227f350
RandomAgenda_XP2::~RandomAgenda_XP2() = default;

// Linux XP2 RVA 0x229c7b0
void RandomAgenda_XP2::SetRandomAgendaCollection(RandomAgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}

} // namespace GameCore::Definition
