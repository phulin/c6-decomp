#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
inline void GameCore::Definition::ProposalType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ProposalType::SetIsBigVersion(bool bigVersion) {
    this->m_BigVersion = bigVersion;
}
inline void GameCore::Definition::ProposalType::SetSort(int32 sort) {
    this->m_Sort = sort;
}
inline void GameCore::Definition::ProposalType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ProposalType::GetTypeHash() const {
    return m_ProposalTypeHash;
}
namespace GameCore::Definition {
inline void ProposalType::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProposalType::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProposalType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void ProposalType::SetIcon(const GameCore::Optional<int> & icon) {
    m_Icon = icon;
}
}
