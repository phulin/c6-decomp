#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Era_XP1 : public IProperties {
public:
    std::string m_EraType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2232ed0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c8ca0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2232ee0
    void SetGameEraMaximumTurns(const std::optional<std::int32_t>& gameEraMaximumTurns) { m_GameEraMaximumTurns = gameEraMaximumTurns; }
    // Linux XP2 RVA 0x2232ef0
    void SetGameEraMinimumTurns(const std::optional<std::int32_t>& gameEraMinimumTurns) { m_GameEraMinimumTurns = gameEraMinimumTurns; }
    // Linux XP2 RVA 0x2232f00
    void SetLiberatedEnvoys(std::int32_t liberatedEnvoys) { m_LiberatedEnvoys = liberatedEnvoys; }

    std::optional<std::int32_t> m_GameEraMaximumTurns{};
    std::optional<std::int32_t> m_GameEraMinimumTurns{};

    // Linux XP2 RVA 0x299de10
    [[nodiscard]] std::optional<std::int32_t> GetGameEraMaximumTurns() const { return m_GameEraMaximumTurns; }
    // Linux XP2 RVA 0x299ddf0
    [[nodiscard]] std::optional<std::int32_t> GetGameEraMinimumTurns() const { return m_GameEraMinimumTurns; }

    std::uint32_t m_EraTypeHash{};
    std::int32_t m_LiberatedEnvoys{};

    // Linux XP2 RVA 0x2b25ae0
    [[nodiscard]] std::int32_t GetLiberatedEnvoys() const { return m_LiberatedEnvoys; }
    // Linux XP2 RVA 0x22c91d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232e80
    static void Construct();
    // XP2 declaration 0x227ba60
    // XP2 declaration 0x227ba90
    void Destruct();
    // XP2 declaration 0x231bdf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
