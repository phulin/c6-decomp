#pragma once
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomAgendaForCivic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgendaForCivic::SetNumAgendas(int32 numAgendas) {
    this->m_NumAgendas = numAgendas;
}
inline int32 GameCore::Definition::RandomAgendaForCivic::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomAgendaForCivic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomAgendaForCivic::GetTypeHash() const {
    return m_CivicTypeHash;
}
inline int32 GameCore::Definition::RandomAgendaForCivic::GetNumAgendas() const {
    return m_NumAgendas;
}
namespace GameCore::Definition {
inline void RandomAgendaForCivic::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(civicType);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaForCivic::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
    } else {
        m_VisibilityType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaForCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }
}
namespace GameCore::Definition {
inline void RandomAgendaForCivic::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) { m_VisibilityReference = visibilityReference; }
}
namespace GameCore::Definition {
inline void RandomAgendaForCivic::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * RandomAgendaForCivic::GetCivicReference() const { return m_CivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Visibility * RandomAgendaForCivic::GetVisibilityReference() const { return m_VisibilityReference; }
}
namespace GameCore::Definition {
inline RandomAgendaForCivic::~RandomAgendaForCivic() = default;
}
namespace GameCore::Definition {
inline const AgendaTagReferenceCollection & RandomAgendaForCivic::GetAgendaTagCollection() const {
    return m_AgendaTagCollection;
}
}
namespace GameCore::Definition {
inline void RandomAgendaForCivic::SetAgendaTagCollection(AgendaTagReferenceCollection && agendaTagCollection) {
    m_AgendaTagCollection = std::move(agendaTagCollection);
}
}
