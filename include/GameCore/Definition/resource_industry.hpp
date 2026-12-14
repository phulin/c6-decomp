#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ResourceIndustry : public IProperties {
public:
    std::optional<std::string> m_ResourceEffectTExt{};

    // Linux XP2 RVA 0x2d987a0
    [[nodiscard]] const char* GetResourceEffectTExt() const { return m_ResourceEffectTExt ? m_ResourceEffectTExt->c_str() : nullptr; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2300770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResourceTypeHash; }

};
}
