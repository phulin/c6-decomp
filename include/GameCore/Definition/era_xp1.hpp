#pragma once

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

};
}
