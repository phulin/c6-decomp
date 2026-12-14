#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class ProposalBlocker : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22440d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f40d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22f4600
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProposalBlockerTypeHash; }

    // XP2 declaration 0x2207540
    void SetDescription(const char * description);
    // XP2 declaration 0x2207560
    void SetProposalBlockerType(const char * proposalBlockerType);
    ProposalBlocker();
    virtual ~ProposalBlocker();
    // XP2 declaration 0x231d700
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d730
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ProposalBlockerTypeHash;  // 0x18
    std::string m_Description;  // 0x20
    std::string m_ProposalBlockerType;  // 0x28
};

} // namespace GameCore::Definition
