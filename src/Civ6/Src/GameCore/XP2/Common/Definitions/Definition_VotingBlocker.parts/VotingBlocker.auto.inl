#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.parts/VotingBlocker.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void VotingBlocker::SetVotingBlockerType(const char * votingBlockerType) {
    if (votingBlockerType) {
        m_VotingBlockerType = votingBlockerType;
        m_VotingBlockerTypeHash = GameCore::Utilities::MakeHash(votingBlockerType);
    } else {
        m_VotingBlockerType.Empty();
        m_VotingBlockerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void VotingBlocker::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
