#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedVolcano : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_VolcanoCivilizations{};

    // Linux XP2 RVA 0x295dee0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2dd96e0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetVolcanoCivilizations() const { return m_VolcanoCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedVolcanoTypeHash{};

    // Linux XP2 RVA 0x2907600
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ed6a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedVolcanoTypeHash; }

};
}
