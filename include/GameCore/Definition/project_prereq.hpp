#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ProjectPrereq : public IProperties {
public:
    const Project* m_PrereqProjectReference{};

    // Linux XP2 RVA 0x1fe2920
    [[nodiscard]] const Project* GetPrereqProjectReference() const { return m_PrereqProjectReference; }

    std::int32_t m_MinimumPlayerInstances{};

    // Linux XP2 RVA 0x285fd60
    [[nodiscard]] std::int32_t GetMinimumPlayerInstances() const { return m_MinimumPlayerInstances; }

};
}
