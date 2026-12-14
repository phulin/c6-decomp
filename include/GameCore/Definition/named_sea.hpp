#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedSea : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_SeaCivilizations{};

    // Linux XP2 RVA 0x2df29a0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2df2ff0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetSeaCivilizations() const { return m_SeaCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedSeaTypeHash{};

    // Linux XP2 RVA 0x2df2f70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ecb70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedSeaTypeHash; }

};
}
