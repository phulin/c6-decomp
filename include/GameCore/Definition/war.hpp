#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class War : public IProperties {
public:
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Name{};
    std::string m_WarType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2277a60
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x295d020
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2319130
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_WarTypeHash{};

    // Linux XP2 RVA 0x2319660
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_WarTypeHash; }
    // Linux XP2 RVA 0x2c6db10
    [[nodiscard]] std::uint32_t GetWarTypeHash() const { return m_WarTypeHash; }

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetWarType(const char * warType);
    // XP2 declaration 0x22779e0
    static void Construct();
    // XP2 declaration 0x2281df0
    // XP2 declaration 0x2281e30
    void Destruct();
    // XP2 declaration 0x231f3e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
