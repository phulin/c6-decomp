#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Era_XP1 : public IProperties {
public:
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

public:
    // XP2 declaration 0x21f7f40
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232e80
    static void Construct();
    // XP2 declaration 0x2232ed0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2232ee0
    // DWARF: void SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns);
    void SetGameEraMaximumTurns(const ::xp2::Type<"GameCore::Optional<int>"> & gameEraMaximumTurns);
    // XP2 declaration 0x2232ef0
    // DWARF: void SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns);
    void SetGameEraMinimumTurns(const ::xp2::Type<"GameCore::Optional<int>"> & gameEraMinimumTurns);
    // XP2 declaration 0x2232f00
    void SetLiberatedEnvoys(int32_t liberatedEnvoys);
    // XP2 declaration 0x227ba60
    // XP2 declaration 0x227ba90
    void Destruct();
    // XP2 declaration 0x22c8ca0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bdf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231be20
    const char * GetTypeName() const;
};
}
