#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CommemorationType : public IProperties {
public:
    std::string m_CommemorationType{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    // Linux XP2 RVA 0x2104300
    [[nodiscard]] const char* GetCommemorationType() const { return m_CommemorationType.c_str(); }
    // Linux XP2 RVA 0x299de90
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x299de80
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CommemorationTypeHash{};

    // Linux XP2 RVA 0x2112850
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22b9e90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CommemorationTypeHash; }

};
}
