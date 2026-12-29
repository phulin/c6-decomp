#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomAgendaInEra::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgendaInEra::SetNumAgendas(int32 numAgendas) {
    this->m_NumAgendas = numAgendas;
}
inline int32 GameCore::Definition::RandomAgendaInEra::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomAgendaInEra::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomAgendaInEra::GetTypeHash() const {
    return m_EraTypeHash;
}
inline int32 GameCore::Definition::RandomAgendaInEra::GetNumAgendas() const {
    return m_NumAgendas;
}
namespace GameCore::Definition {
inline void RandomAgendaInEra::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaInEra::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
    } else {
        m_VisibilityType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaInEra::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void RandomAgendaInEra::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) { m_VisibilityReference = visibilityReference; }
}
namespace GameCore::Definition {
inline void RandomAgendaInEra::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * RandomAgendaInEra::GetEraReference() const { return m_EraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Visibility * RandomAgendaInEra::GetVisibilityReference() const { return m_VisibilityReference; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const AgendaTagReferenceCollection & RandomAgendaInEra::GetAgendaTagCollection() const {
    return m_AgendaTagCollection;
}
}
namespace GameCore::Definition {
inline void RandomAgendaInEra::SetAgendaTagCollection(AgendaTagReferenceCollection && agendaTagCollection) {
    m_AgendaTagCollection = std::move(agendaTagCollection);
}
}
