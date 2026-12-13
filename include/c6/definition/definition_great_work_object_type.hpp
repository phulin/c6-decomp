#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GreatWorkObjectType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};

    // Linux XP2 RVA 0x203b950
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c60410
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x203be90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkObjectTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkObjectType
    // XP2 declaration 0x2238f90
    GreatWorkObjectType();
    // XP2 declaration 0x227ced0
    // XP2 declaration 0x227cf20
    virtual ~GreatWorkObjectType();  // virtual slot 0
    // No separate body
    GreatWorkObjectType(const GameCore::Definition::GreatWorkObjectType &);
    // No separate body
    GreatWorkObjectType(GameCore::Definition::GreatWorkObjectType &&);
    // No separate body
    GameCore::Definition::GreatWorkObjectType & operator=(const GameCore::Definition::GreatWorkObjectType &);
    // No separate body
    GameCore::Definition::GreatWorkObjectType & operator=(GameCore::Definition::GreatWorkObjectType &&);
    // XP2 declaration 0x2287770
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239030
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22da9d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e2c40  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2c603d0
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x21fda60
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x29d3e70
    const char * GetIconString() const;
    // XP2 declaration 0x21fdaa0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x29d3e60
    const char * GetName() const;
    // XP2 declaration 0x21fdac0
    void SetName(const char * name);
    // No separate body
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21fdae0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // No separate body
    int32 GetValue() const;
    // XP2 declaration 0x2239040
    void SetValue(int32 value);
    // XP2 declaration 0x2b627e0  stock definition
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
    // XP2 declaration 0x22968c0
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x203b900
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x22968f0
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x231c890
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_Value;  // offset 0x1c
    String::Basic m_GreatWorkObjectType;  // offset 0x20
    String::Basic m_IconString;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
    String::Basic m_PseudoYieldType;  // offset 0x38
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;  // offset 0x40
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // offset 0x58
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class GreatWorkObjectTypeBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkObjectTypeBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2296880
    static const char * GetPropertySql();
    // XP2 declaration 0x22968b0
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkObjectTypeCollectionBuilder
namespace GameCore::Definition {
class GreatWorkObjectTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fdb00
    static GameCore::Definition::GreatWorkObjectType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdc00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdc10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWorkObjectTypePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22968d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22968e0
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};
}
#endif // XP2 scaffold
