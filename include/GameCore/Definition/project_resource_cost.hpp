#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_ResourceCost : public IProperties {
public:
    const Project* m_ProjectReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x285f690
    [[nodiscard]] const Project* GetProjectReference() const { return m_ProjectReference; }
    // Linux XP2 RVA 0x285f6a0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }

    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x285f6b0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

};
}
