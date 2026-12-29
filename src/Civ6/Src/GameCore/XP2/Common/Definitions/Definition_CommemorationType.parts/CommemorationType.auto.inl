#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
