#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWorkObjectType : public IProperties {
public:
    std::string m_GreatWorkObjectType{};
    std::string m_IconString{};
    std::string m_Name{};
    DefinitionReferenceCollection<Building> m_BuildingCollection{};

    // Linux XP2 RVA 0x2b627e0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetBuildingCollection() const { return m_BuildingCollection; }
    // Linux XP2 RVA 0x2c603d0
    [[nodiscard]] const char* GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
    // Linux XP2 RVA 0x29d3e70
    [[nodiscard]] const char* GetIconString() const { return m_IconString.c_str(); }
    // Linux XP2 RVA 0x29d3e60
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20e2c40
    [[nodiscard]] const char* GetTypeName() const { return m_GreatWorkObjectType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};

    // Linux XP2 RVA 0x203b950
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c60410
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x203be90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkObjectTypeHash; }

};
}
