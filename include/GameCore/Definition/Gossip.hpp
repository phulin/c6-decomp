#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Gossip : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2235ca0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x295be20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22d0ca0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22d11d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GossipTypeHash; }
    // Linux XP2 RVA 0x29c43c0
    [[nodiscard]] std::int32_t GetErasUntilObsolete() const { return m_ErasUntilObsolete; }
    // Linux XP2 RVA 0x2235cb0
    void SetErasUntilObsolete(std::int32_t erasUntilObsolete) { m_ErasUntilObsolete = erasUntilObsolete; }
    // Linux XP2 RVA 0x29b3620
    [[nodiscard]] bool IsFilter() const { return m_Filter; }
    // Linux XP2 RVA 0x2235cc0
    void SetIsFilter(bool filter) { m_Filter = filter; }
    // Linux XP2 RVA 0x29b3630
    [[nodiscard]] std::uint32_t GetGossipTypeHash() const { return m_GossipTypeHash; }
    // Linux XP2 RVA 0x29c5610
    [[nodiscard]] std::int32_t GetLevelRequired() const { return m_LevelRequired; }
    // Linux XP2 RVA 0x2235cd0
    void SetLevelRequired(std::int32_t levelRequired) { m_LevelRequired = levelRequired; }
    // Linux XP2 RVA 0x2756e30
    [[nodiscard]] std::int32_t GetVisibilityLevel() const { return m_VisibilityLevel; }
    // Linux XP2 RVA 0x2235ce0
    void SetVisibilityLevel(std::int32_t visibilityLevel) { m_VisibilityLevel = visibilityLevel; }

    // XP2 declaration 0x21fa680
    void SetDescription(const char * description);
    // XP2 declaration 0x21fa6e0
    void SetGossipType(const char * gossipType);
    // XP2 declaration 0x21fa720
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x21fa7a0
    void SetMessage(const char * message);
    Gossip();
    virtual ~Gossip();
    // XP2 declaration 0x231c2c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c2f0
    const char * GetTypeName() const;
    // XP2 declaration 0x295be30
    const char * GetDescription() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_GossipTypeHash;  // 0x18
    std::uint32_t m_GroupTypeHash;  // 0x1c
    std::int32_t m_ErasUntilObsolete;  // 0x20
    std::int32_t m_LevelRequired;  // 0x24
    std::int32_t m_VisibilityLevel;  // 0x28
    std::string m_GossipType;  // 0x30
    std::string m_Message;  // 0x38
    std::optional<std::string> m_Description;  // 0x40
    std::optional<std::string> m_GroupType;  // 0x50
    bool m_Filter;  // 0x60
};

} // namespace GameCore::Definition
