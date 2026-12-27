#pragma once
#include "GameCore/Definition/Project_XP1.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline float GameCore::Definition::Project_XP1::GetIdentityPerCitizenChange() const {
    return m_IdentityPerCitizenChange;
}
inline uint32 GameCore::Definition::Project_XP1::GetTypeHash() const {
    return m_ProjectTypeHash;
}
inline void GameCore::Definition::Project_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_XP1::SetIdentityPerCitizenChange(float identityPerCitizenChange) {
    this->m_IdentityPerCitizenChange = identityPerCitizenChange;
}
inline void GameCore::Definition::Project_XP1::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline void GameCore::Definition::Project_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Project_XP1::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}
namespace GameCore::Definition {
inline void Project_XP1::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Project_XP1::~Project_XP1() = default;
}
