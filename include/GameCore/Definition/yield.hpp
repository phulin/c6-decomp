#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Yield : public IProperties {
public:
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_YieldType{};

    // Linux XP2 RVA 0x2bcd380
    [[nodiscard]] const char* GetIconString() const { return m_IconString.c_str(); }
    // Linux XP2 RVA 0x21e3ab0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20e2bf0
    [[nodiscard]] const char* GetTypeName() const { return m_YieldType.c_str(); }
    // Linux XP2 RVA 0x1fe47c0
    [[nodiscard]] const char* GetYieldType() const { return m_YieldType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};

    // Linux XP2 RVA 0x1fe51e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff73b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_YieldTypeHash; }
    // Linux XP2 RVA 0x24295a0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}
