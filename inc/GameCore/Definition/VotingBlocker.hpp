#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~VotingBlocker();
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
