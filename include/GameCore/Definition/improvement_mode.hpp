#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_MODE : public IProperties {
public:
    bool m_Industry{};

    // Linux XP2 RVA 0x264caa0
    [[nodiscard]] bool IsIndustry() const { return m_Industry; }

    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x22deee0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

};
}
