#pragma once
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/CommemorationType.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::CommemorationType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CommemorationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CommemorationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CommemorationType::GetTypeHash() const {
    return m_CommemorationTypeHash;
}
namespace GameCore::Definition {
inline const char * CommemorationType::GetCommemorationType() const { return m_CommemorationType.c_str(); }
}
namespace GameCore::Definition {
inline void CommemorationType::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
        m_CommemorationTypeHash = GameCore::Utilities::MakeHash(commemorationType);
    } else {
        m_CommemorationType.Empty();
        m_CommemorationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void CommemorationType::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
}
namespace GameCore::Definition {
inline void CommemorationType::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }
}
namespace GameCore::Definition {
inline void CommemorationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CommemorationType::GetTypeName() const {
    return m_CommemorationType.c_str();
}
}
namespace GameCore::Definition {
inline CommemorationType::~CommemorationType() = default;
}
namespace GameCore::Definition {
inline void CommemorationType::SetCommemorationCollection(CommemorationModifiersReferenceCollection && commemorationCollection) {
    m_CommemorationCollection = std::move(commemorationCollection);
}
}
namespace GameCore::Definition {
inline void CommemorationType::SetComplimentCollection(ComplimentModifiersReferenceCollection && complimentCollection) {
    m_ComplimentCollection = std::move(complimentCollection);
}
}
