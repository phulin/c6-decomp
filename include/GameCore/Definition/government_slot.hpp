#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernmentSlot : public IProperties {
public:
    std::string m_GovernmentSlotType{};
    bool m_AllowsAnyPolicy{};

    // Linux XP2 RVA 0x20e2de0
    [[nodiscard]] const char* GetTypeName() const { return m_GovernmentSlotType.c_str(); }
    // Linux XP2 RVA 0x203b490
    [[nodiscard]] bool IsAllowsAnyPolicy() const { return m_AllowsAnyPolicy; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentSlotTypeHash{};

    // Linux XP2 RVA 0x2036810
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x203c3e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentSlotTypeHash; }

};
}
