#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CoastalLowland : public IProperties {
public:
    std::string m_Name{};

    // Linux XP2 RVA 0x295e9f0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CoastalLowlandTypeHash{};
    std::uint32_t m_FloodedEventHash{};
    std::uint32_t m_SubmergedEventHash{};

    // Linux XP2 RVA 0x295e880
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974470
    [[nodiscard]] std::uint32_t GetFloodedEventHash() const { return m_FloodedEventHash; }
    // Linux XP2 RVA 0x2974480
    [[nodiscard]] std::uint32_t GetSubmergedEventHash() const { return m_SubmergedEventHash; }
    // Linux XP2 RVA 0x22b9370
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CoastalLowlandTypeHash; }

};
}
