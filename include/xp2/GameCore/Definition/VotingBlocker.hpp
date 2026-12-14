#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class VotingBlocker : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2038ed0
    bool IsNoDownvote() const;
    // XP2 declaration 0x2038ee0
    bool IsNoUpvote() const;
    // XP2 declaration 0x2051360
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x221f210
    void SetDescription(const char * description);
    // XP2 declaration 0x221f230
    void SetVotingBlockerType(const char * votingBlockerType);
    // XP2 declaration 0x2277840
    VotingBlocker();
    // XP2 declaration 0x22778a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22778b0
    void SetIsNoDownvote(bool noDownvote);
    // XP2 declaration 0x22778c0
    void SetIsNoUpvote(bool noUpvote);
    // XP2 declaration 0x2281d50
    // XP2 declaration 0x2281d80
    virtual ~VotingBlocker();
    // XP2 declaration 0x2318910
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f380
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f3b0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_VotingBlockerTypeHash;  // 0x18
    String::Basic m_Description;  // 0x20
    String::Basic m_VotingBlockerType;  // 0x28
    bool m_NoDownvote;  // 0x30
    bool m_NoUpvote;  // 0x30
};

} // namespace xp2::GameCore::Definition
