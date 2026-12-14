#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class ProposalType : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2244170
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f4900
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22f4e30
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProposalTypeHash; }
    // Linux XP2 RVA 0x2244180
    void SetIsBigVersion(bool bigVersion) { m_BigVersion = bigVersion; }
    // Linux XP2 RVA 0x2244190
    void SetIcon(const std::optional<std::int32_t>& icon) { m_Icon = icon; }
    // Linux XP2 RVA 0x27ba8a0
    [[nodiscard]] std::uint32_t GetProposalTypeHash() const { return m_ProposalTypeHash; }
    // Linux XP2 RVA 0x22441a0
    void SetSort(std::int32_t sort) { m_Sort = sort; }

    // XP2 declaration 0x2207660
    void SetDescription(const char * description);
    // XP2 declaration 0x2207680
    void SetName(const char * name);
    // XP2 declaration 0x22076a0
    void SetProposalType(const char * proposalType);
    ProposalType();
    virtual ~ProposalType();
    // XP2 declaration 0x231d760
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d790
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ProposalTypeHash;  // 0x18
    std::int32_t m_Sort;  // 0x1c
    std::optional<std::int32_t> m_Icon;  // 0x20
    std::string m_Description;  // 0x28
    std::string m_Name;  // 0x30
    std::optional<std::string> m_ProposalType;  // 0x38
    bool m_BigVersion;  // 0x48
};

} // namespace GameCore::Definition
