#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedMountain : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_MountainCivilizations{};

    // Linux XP2 RVA 0x2df2c30
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetMountainCivilizations() const { return m_MountainCivilizations; }
    // Linux XP2 RVA 0x295dc80
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedMountainTypeHash{};

    // Linux XP2 RVA 0x295db10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ea9e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedMountainTypeHash; }

};
}
