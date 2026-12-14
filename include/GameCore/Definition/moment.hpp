#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Moment : public IProperties {
public:
    std::optional<std::int32_t> m_EraScore{};
    std::optional<std::int32_t> m_RepeatTurnCooldown{};
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_InstanceDescription{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};
    const Era* m_ObsoleteEraReference{};

    // Linux XP2 RVA 0x29e12f0
    [[nodiscard]] const char* GetDescription() const { return m_Description.c_str(); }
    // Linux XP2 RVA 0x29db630
    [[nodiscard]] std::optional<std::int32_t> GetEraScore() const { return m_EraScore; }
    // Linux XP2 RVA 0x29e12c0
    [[nodiscard]] const char* GetInstanceDescription() const { return m_InstanceDescription ? m_InstanceDescription->c_str() : nullptr; }
    // Linux XP2 RVA 0x29db680
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x29db670
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
    // Linux XP2 RVA 0x295bea0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29db690
    [[nodiscard]] const Era* GetObsoleteEraReference() const { return m_ObsoleteEraReference; }
    // Linux XP2 RVA 0x29db6a0
    [[nodiscard]] std::optional<std::int32_t> GetRepeatTurnCooldown() const { return m_RepeatTurnCooldown; }

    std::uint32_t m_MomentTypeHash{};

    // Linux XP2 RVA 0x22e69c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MomentTypeHash; }

};
}
