#pragma once
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomAgenda_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgenda_XP2::SetIsRequiresReligion(bool requiresReligion) {
    this->m_RequiresReligion = requiresReligion;
}
inline int32 GameCore::Definition::RandomAgenda_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomAgenda_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomAgenda_XP2::GetTypeHash() const {
    return m_AgendaTypeHash;
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) { m_AgendaReference = agendaReference; }
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline RandomAgenda_XP2::~RandomAgenda_XP2() = default;
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::SetRandomAgendaCollection(RandomAgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}
}
