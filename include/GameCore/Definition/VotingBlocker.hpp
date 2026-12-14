#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class VotingBlocker : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22778a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2318910
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2051360
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VotingBlockerTypeHash; }
    // Linux XP2 RVA 0x2038ed0
    [[nodiscard]] bool IsNoDownvote() const { return m_NoDownvote; }
    // Linux XP2 RVA 0x22778b0
    void SetIsNoDownvote(bool noDownvote) { m_NoDownvote = noDownvote; }
    // Linux XP2 RVA 0x2038ee0
    [[nodiscard]] bool IsNoUpvote() const { return m_NoUpvote; }
    // Linux XP2 RVA 0x22778c0
    void SetIsNoUpvote(bool noUpvote) { m_NoUpvote = noUpvote; }

    // XP2 declaration 0x221f210
    void SetDescription(const char * description);
    // XP2 declaration 0x221f230
    void SetVotingBlockerType(const char * votingBlockerType);
    VotingBlocker();
    virtual ~VotingBlocker();
    // XP2 declaration 0x231f380
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f3b0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_VotingBlockerTypeHash;  // 0x18
    std::string m_Description;  // 0x20
    std::string m_VotingBlockerType;  // 0x28
    bool m_NoDownvote;  // 0x30
    bool m_NoUpvote;  // 0x30
};

} // namespace GameCore::Definition
