#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Policy : public IProperties {
public:
    std::optional<bool> m_RequiresGovernmentUnlock{};

    // Linux XP2 RVA 0x2a80e60
    [[nodiscard]] std::optional<bool> IsRequiresGovernmentUnlock() const { return m_RequiresGovernmentUnlock; }

    std::string m_PolicyType{};
    bool m_ExplicitUnlock{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const GovernmentSlot* m_SlotReference{};

    // Linux XP2 RVA 0x203b140
    [[nodiscard]] const char* GetPolicyType() const { return m_PolicyType.c_str(); }
    // Linux XP2 RVA 0x20368f0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x26ae220
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2036800
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const { return m_SlotReference; }
    // Linux XP2 RVA 0x231d480
    [[nodiscard]] const char* GetTypeName() const { return m_PolicyType.c_str(); }
    // Linux XP2 RVA 0x2a80e50
    [[nodiscard]] bool IsExplicitUnlock() const { return m_ExplicitUnlock; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PolicyTypeHash{};

    // Linux XP2 RVA 0x20364d0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21d5fb0
    [[nodiscard]] std::uint32_t GetPolicyTypeHash() const { return m_PolicyTypeHash; }
    // Linux XP2 RVA 0x2036890
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PolicyTypeHash; }

};
}
