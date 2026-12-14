#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Discussion : public IProperties {
public:
    std::optional<std::string> m_EmergencyType{};

    // Linux XP2 RVA 0x2c4f9a0
    [[nodiscard]] const char* GetEmergencyType() const { return m_EmergencyType ? m_EmergencyType->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiscussionTypeHash{};
    std::uint32_t m_EmergencyTypeHash{};

    // Linux XP2 RVA 0x2038e00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c4f9d0
    [[nodiscard]] std::uint32_t GetDiscussionTypeHash() const { return m_DiscussionTypeHash; }
    // Linux XP2 RVA 0x27ba8c0
    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }
    // Linux XP2 RVA 0x20511f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiscussionTypeHash; }

};
}
