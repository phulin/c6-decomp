#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/RandomAgenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2244390
void GameCore::Definition::RandomAgenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22443a0
void GameCore::Definition::RandomAgenda::SetGameLimit(int32 gameLimit) {
    this->m_GameLimit = gameLimit;
}

// Linux XP2 RVA 0x2282650
int32 GameCore::Definition::RandomAgenda::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f6170
void GameCore::Definition::RandomAgenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f66a0
uint32 GameCore::Definition::RandomAgenda::GetTypeHash() const {
    return m_AgendaTypeHash;
}

// Linux XP2 RVA 0x29fbb60
int32 GameCore::Definition::RandomAgenda::GetGameLimit() const {
    return m_GameLimit;
}

// Linux XP2 RVA 0x29fbbe0
uint32 GameCore::Definition::RandomAgenda::GetAgendaTypeHash() const {
    return m_AgendaTypeHash;
}

// Linux XP2 RVA 0x29fbce0
uint32 GameCore::Definition::RandomAgenda::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207d80
void RandomAgenda::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}

// Linux XP2 RVA 0x229bee0
void RandomAgenda::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) { m_AgendaReference = agendaReference; }

// Linux XP2 RVA 0x231d880
void RandomAgenda::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d8b0
const char * RandomAgenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x29fbc80
const GameCore::Definition::Agenda * RandomAgenda::GetAgendaReference() const { return m_AgendaReference; }

// Linux XP2 RVA 0x2244340
RandomAgenda::RandomAgenda() = default;

// Linux XP2 RVA 0x227f0f0
// Linux XP2 RVA 0x227f120
RandomAgenda::~RandomAgenda() = default;

// Linux XP2 RVA 0x229c170
void RandomAgenda::SetLeaderCollection(LeaderReferenceCollection && leaderCollection) {
    m_LeaderCollection = std::move(leaderCollection);
}

} // namespace GameCore::Definition
