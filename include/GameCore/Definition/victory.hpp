#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Victory : public IProperties {
public:
    std::string m_RequirementSetId{};
    std::string m_VictoryType{};
    bool m_EnabledByDefault{};
    bool m_RequiresMultipleTeams{};

    // Linux XP2 RVA 0x2a34a80
    [[nodiscard]] const char* GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
    // Linux XP2 RVA 0x231f290
    [[nodiscard]] const char* GetTypeName() const { return m_VictoryType.c_str(); }
    // Linux XP2 RVA 0x2a349f0
    [[nodiscard]] bool IsEnabledByDefault() const { return m_EnabledByDefault; }
    // Linux XP2 RVA 0x2a34ad0
    [[nodiscard]] bool IsRequiresMultipleTeams() const { return m_RequiresMultipleTeams; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VictoryTypeHash{};

    // Linux XP2 RVA 0x206df20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x23175b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VictoryTypeHash; }

};
}
