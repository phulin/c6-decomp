#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class Gossip : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetErasUntilObsolete() const;
    void SetErasUntilObsolete(std::int32_t erasUntilObsolete);
    [[nodiscard]] bool IsFilter() const;
    void SetIsFilter(bool filter);
    [[nodiscard]] std::uint32_t GetGossipTypeHash() const;
    [[nodiscard]] std::int32_t GetLevelRequired() const;
    void SetLevelRequired(std::int32_t levelRequired);
    [[nodiscard]] std::int32_t GetVisibilityLevel() const;
    void SetVisibilityLevel(std::int32_t visibilityLevel);

    void SetDescription(const char * description);
    void SetGossipType(const char * gossipType);
    void SetGroupType(const char * groupType);
    void SetMessage(const char * message);
    Gossip();
    virtual ~Gossip();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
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
