#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class VotingBlocker : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] bool IsNoDownvote() const;
    void SetIsNoDownvote(bool noDownvote);
    [[nodiscard]] bool IsNoUpvote() const;
    void SetIsNoUpvote(bool noUpvote);

    void SetDescription(const char * description);
    void SetVotingBlockerType(const char * votingBlockerType);
    VotingBlocker();
    virtual ~VotingBlocker();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
