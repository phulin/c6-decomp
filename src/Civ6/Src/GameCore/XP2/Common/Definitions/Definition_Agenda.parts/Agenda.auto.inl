#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Agenda::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Agenda::GetTypeHash() const {
    return m_AgendaTypeHash;
}
inline void GameCore::Definition::Agenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Agenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * Agenda::GetAgendaType() const { return m_AgendaType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Agenda::GetOperationList() const {
    return m_OperationList.IsValid() ? m_OperationList.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void Agenda::SetAgendaType(const char * agendaType) {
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
inline void Agenda::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Agenda::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    m_FirstExclusions = std::move(firstExclusions);
}
}
namespace GameCore::Definition {
inline void Agenda::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Agenda::GetTypeName() const {
    return m_AgendaType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Agenda::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const AgendaReferenceCollection & Agenda::GetFirstExclusions() const {
    return m_FirstExclusions;
}
}
namespace GameCore::Definition {
inline void Agenda::SetRandomAgendaCollection(RandomAgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}
}
namespace GameCore::Definition {
inline const AgendaReferenceCollection & Agenda::GetSecondExclusions() const {
    return m_SecondExclusions;
}
}
namespace GameCore::Definition {
inline void Agenda::SetSecondExclusions(AgendaReferenceCollection && secondExclusions) {
    m_SecondExclusions = std::move(secondExclusions);
}
}
namespace GameCore::Definition {
inline void Agenda::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}
}
