#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Religion : public IProperties {
public:
    std::string m_Name{};
    std::string m_ReligionType{};
    bool m_RequiresCustomName{};

    // Linux XP2 RVA 0x27673d0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29074a0
    [[nodiscard]] const char* GetReligionType() const { return m_ReligionType.c_str(); }
    // Linux XP2 RVA 0x231dcc0
    [[nodiscard]] const char* GetTypeName() const { return m_ReligionType.c_str(); }
    // Linux XP2 RVA 0x217a4e0
    [[nodiscard]] bool IsRequiresCustomName() const { return m_RequiresCustomName; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ReligionTypeHash{};

    // Linux XP2 RVA 0x217a490
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2907750
    [[nodiscard]] std::uint32_t GetReligionTypeHash() const { return m_ReligionTypeHash; }
    // Linux XP2 RVA 0x217a740
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ReligionTypeHash; }

};
}
