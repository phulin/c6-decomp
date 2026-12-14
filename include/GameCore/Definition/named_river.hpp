#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedRiver : public IProperties {
public:
    std::string m_Name{};
    DefinitionReferenceCollection<Civilization> m_RiverCivilizations{};

    // Linux XP2 RVA 0x295dea0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2dea2f0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetRiverCivilizations() const { return m_RiverCivilizations; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedRiverTypeHash{};

    // Linux XP2 RVA 0x295dd30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22ec040
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NamedRiverTypeHash; }

};
}
