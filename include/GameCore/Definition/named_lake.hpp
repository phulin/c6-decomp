#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedLake : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_LakeCivilizations{};

    // Linux XP2 RVA 0x2df2d70
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetLakeCivilizations() const { return m_LakeCivilizations; }
    // Linux XP2 RVA 0x2df2900
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedLakeTypeHash{};

    // Linux XP2 RVA 0x2df2cf0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22e9eb0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedLakeTypeHash; }

};
}
