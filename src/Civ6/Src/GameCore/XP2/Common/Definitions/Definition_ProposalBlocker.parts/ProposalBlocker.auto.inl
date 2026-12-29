#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::ProposalBlocker::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ProposalBlocker::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ProposalBlocker::GetTypeHash() const {
    return m_ProposalBlockerTypeHash;
}
namespace GameCore::Definition {
inline void ProposalBlocker::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProposalBlocker::SetProposalBlockerType(const char * proposalBlockerType) {
    if (proposalBlockerType) {
        m_ProposalBlockerType = proposalBlockerType;
        m_ProposalBlockerTypeHash = GameCore::Utilities::MakeHash(proposalBlockerType);
    } else {
        m_ProposalBlockerType.Empty();
        m_ProposalBlockerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void ProposalBlocker::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
