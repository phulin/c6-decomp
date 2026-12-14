#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Resource_Condition : public IProperties {
public:
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2b74850
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2b74840
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }

};
}
