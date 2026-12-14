#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedOcean : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_OceanCivilizations{};

    // Linux XP2 RVA 0x2df2a30
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2eb0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetOceanCivilizations() const { return m_OceanCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedOceanTypeHash{};

    // Linux XP2 RVA 0x2df2e30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22eb510
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedOceanTypeHash; }

};
}
