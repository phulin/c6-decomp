#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorReplace : public IProperties {
public:
    const Governor* m_BaseGovernorReference{};

    // Linux XP2 RVA 0x2b0d5b0
    [[nodiscard]] const Governor* GetBaseGovernorReference() const { return m_BaseGovernorReference; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b0d5c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}
