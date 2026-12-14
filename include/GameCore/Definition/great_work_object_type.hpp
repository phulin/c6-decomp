#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWorkObjectType : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Value{};
    const PseudoYield* m_PseudoYieldReference{};

    // Linux XP2 RVA 0x2287770
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2239030
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22da9d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2239040
    void SetValue(std::int32_t value) { m_Value = value; }
    // Linux XP2 RVA 0x22968c0
    void SetBuildingCollection(BuildingReferenceCollection&& buildingCollection) { m_BuildingCollection = std::move(buildingCollection); }
    // Linux XP2 RVA 0x203b900
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const { return m_PseudoYieldReference; }
    // Linux XP2 RVA 0x22968f0
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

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

    // XP2 declaration 0x21fda60
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x21fdaa0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x21fdac0
    void SetName(const char * name);
    // XP2 declaration 0x21fdae0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x2238f90
    static void Construct();
    // XP2 declaration 0x227ced0
    // XP2 declaration 0x227cf20
    void Destruct();
    // XP2 declaration 0x231c890
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
