#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Improvement_ValidResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_ValidResource::SetIsMustRemoveFeature(bool mustRemoveFeature) {
    this->m_MustRemoveFeature = mustRemoveFeature;
}
inline int32 GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
