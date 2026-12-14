#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_XP2 : public IProperties {
public:
    std::optional<bool> m_FullyPoweredWhileActive{};

    // Linux XP2 RVA 0x28c0310
    [[nodiscard]] std::optional<bool> IsFullyPoweredWhileActive() const { return m_FullyPoweredWhileActive; }

    std::optional<std::int32_t> m_MaxSimultaneousInstances{};
    bool m_UnlocksFromEffect{};
    const Building* m_CreateBuildingReference{};
    const Building* m_RequiredBuildingReference{};

    // Linux XP2 RVA 0x21d61c0
    [[nodiscard]] const Building* GetCreateBuildingReference() const { return m_CreateBuildingReference; }
    // Linux XP2 RVA 0x285fd40
    [[nodiscard]] std::optional<std::int32_t> GetMaxSimultaneousInstances() const { return m_MaxSimultaneousInstances; }
    // Linux XP2 RVA 0x285fda0
    [[nodiscard]] const Building* GetRequiredBuildingReference() const { return m_RequiredBuildingReference; }
    // Linux XP2 RVA 0x1fe2860
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ProjectTypeHash{};
    std::int32_t m_ReligiousPressureModifier{};
    std::int32_t m_RequiredPowerWhileActive{};

    // Linux XP2 RVA 0x28c5370
    [[nodiscard]] std::int32_t GetReligiousPressureModifier() const { return m_ReligiousPressureModifier; }
    // Linux XP2 RVA 0x28c0370
    [[nodiscard]] std::int32_t GetRequiredPowerWhileActive() const { return m_RequiredPowerWhileActive; }
    // Linux XP2 RVA 0x1fe84f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

};
}
