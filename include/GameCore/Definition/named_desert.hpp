#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedDesert : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_DesertCivilizations{};

    // Linux XP2 RVA 0x2df2b00
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetDesertCivilizations() const { return m_DesertCivilizations; }
    // Linux XP2 RVA 0x295da60
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedDesertTypeHash{};

    // Linux XP2 RVA 0x295d8f0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9380
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedDesertTypeHash; }

};
}
