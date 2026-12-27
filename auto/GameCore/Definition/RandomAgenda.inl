#pragma once
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomAgenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgenda::SetGameLimit(int32 gameLimit) {
    this->m_GameLimit = gameLimit;
}
inline int32 GameCore::Definition::RandomAgenda::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomAgenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomAgenda::GetTypeHash() const {
    return m_AgendaTypeHash;
}
namespace GameCore::Definition {
inline void RandomAgenda::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) { m_AgendaReference = agendaReference; }
}
namespace GameCore::Definition {
inline void RandomAgenda::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline RandomAgenda::~RandomAgenda() = default;
}
namespace GameCore::Definition {
inline void RandomAgenda::SetLeaderCollection(LeaderReferenceCollection && leaderCollection) {
    m_LeaderCollection = std::move(leaderCollection);
}
}
