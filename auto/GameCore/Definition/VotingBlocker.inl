#pragma once
#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Definition/VotingBlocker.inl"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::VotingBlocker::GetTypeHash() const {
    return m_VotingBlockerTypeHash;
}
inline void GameCore::Definition::VotingBlocker::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::VotingBlocker::SetIsNoDownvote(bool noDownvote) {
    this->m_NoDownvote = noDownvote;
}
inline void GameCore::Definition::VotingBlocker::SetIsNoUpvote(bool noUpvote) {
    this->m_NoUpvote = noUpvote;
}
inline void GameCore::Definition::VotingBlocker::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void VotingBlocker::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void VotingBlocker::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline VotingBlocker::~VotingBlocker() = default;
}
