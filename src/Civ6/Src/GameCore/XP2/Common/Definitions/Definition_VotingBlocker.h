#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class VotingBlocker final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VotingBlockerTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_VotingBlockerType;
    bool m_NoDownvote : 1;
    bool m_NoUpvote : 1;
public:
    // XP2 declaration 0x2277840
    VotingBlocker() = default;
    // XP2 declaration 0x2281d50
    // XP2 declaration 0x2281d80
    VotingBlocker(const GameCore::Definition::VotingBlocker &);
    VotingBlocker(GameCore::Definition::VotingBlocker &&);
    GameCore::Definition::VotingBlocker & operator=(const GameCore::Definition::VotingBlocker &);
    GameCore::Definition::VotingBlocker & operator=(GameCore::Definition::VotingBlocker &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22778a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2318910
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2051360
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f3b0
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x221f210
    void SetDescription(const char * description);
    // XP2 declaration 0x2038ed0
    bool IsNoDownvote() const;
    // XP2 declaration 0x22778b0
    void SetIsNoDownvote(bool noDownvote);
    // XP2 declaration 0x2038ee0
    bool IsNoUpvote() const;
    // XP2 declaration 0x22778c0
    void SetIsNoUpvote(bool noUpvote);
    const char * GetVotingBlockerType() const;
    uint32 GetVotingBlockerTypeHash() const;
    // XP2 declaration 0x221f230
    void SetVotingBlockerType(const char * votingBlockerType);
    // XP2 declaration 0x231f380
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class VotingBlocker; }

namespace GameCore::Definition {

class VotingBlockerCollectionBuilder {
public:
    // XP2 declaration 0x221f270
    static GameCore::Definition::VotingBlocker * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f360
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2038ed0
inline bool GameCore::Definition::VotingBlocker::IsNoDownvote() const {
    return m_NoDownvote;
}

// Linux XP2 RVA 0x2038ee0
inline bool GameCore::Definition::VotingBlocker::IsNoUpvote() const {
    return m_NoUpvote;
}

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
