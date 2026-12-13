#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatWork
namespace GameCore::Definition {
class Building_GreatWork : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2227330
    Building_GreatWork();
    // XP2 declaration 0x22795a0
    // XP2 declaration 0x22795e0
    virtual ~Building_GreatWork();  // virtual slot 0
    // No separate body
    Building_GreatWork(const GameCore::Definition::Building_GreatWork &);
    // No separate body
    Building_GreatWork(GameCore::Definition::Building_GreatWork &&);
    // No separate body
    GameCore::Definition::Building_GreatWork & operator=(const GameCore::Definition::Building_GreatWork &);
    // No separate body
    GameCore::Definition::Building_GreatWork & operator=(GameCore::Definition::Building_GreatWork &&);
    // XP2 declaration 0x2285150
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22273c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b1ad0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ede30
    void SetBuildingType(const char * buildingType);
    // No separate body
    const char * GetGreatWorkSlotType() const;
    // XP2 declaration 0x2058ff0  stock definition
    uint32 GetGreatWorkSlotTypeHash() const;
    // XP2 declaration 0x21ede50
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x2059030  stock definition
    int32 GetNonUniquePersonTourism() const;
    // XP2 declaration 0x22273d0
    void SetNonUniquePersonTourism(int32 nonUniquePersonTourism);
    // XP2 declaration 0x2059020  stock definition
    int32 GetNonUniquePersonYield() const;
    // XP2 declaration 0x22273e0
    void SetNonUniquePersonYield(int32 nonUniquePersonYield);
    // XP2 declaration 0x2058fe0  stock definition
    int32 GetNumSlots() const;
    // XP2 declaration 0x22273f0
    void SetNumSlots(int32 numSlots);
    // No separate body
    const char * GetThemingBonusDescription() const;
    // XP2 declaration 0x21ede90
    void SetThemingBonusDescription(const char * themingBonusDescription);
    // XP2 declaration 0x2059010  stock definition
    bool IsThemingSameEras() const;
    // XP2 declaration 0x2227400
    void SetIsThemingSameEras(bool themingSameEras);
    // XP2 declaration 0x2869cd0  stock definition
    bool IsThemingSameObjectType() const;
    // XP2 declaration 0x2227410
    void SetIsThemingSameObjectType(bool themingSameObjectType);
    // XP2 declaration 0x2059050  stock definition
    int32 GetThemingTourismMultiplier() const;
    // XP2 declaration 0x2227420
    void SetThemingTourismMultiplier(int32 themingTourismMultiplier);
    // XP2 declaration 0x2869cc0  stock definition
    bool IsThemingUniqueCivs() const;
    // XP2 declaration 0x2227430
    void SetIsThemingUniqueCivs(bool themingUniqueCivs);
    // XP2 declaration 0x2059000  stock definition
    bool IsThemingUniquePerson() const;
    // XP2 declaration 0x2227440
    void SetIsThemingUniquePerson(bool themingUniquePerson);
    // XP2 declaration 0x2059040  stock definition
    int32 GetThemingYieldMultiplier() const;
    // XP2 declaration 0x2227450
    void SetThemingYieldMultiplier(int32 themingYieldMultiplier);
    // XP2 declaration 0x21d5300
    const GameCore::Definition::GreatWorkObjectTypeReferenceCollection & GetValidObjectTypes() const;
    // XP2 declaration 0x22879b0
    void SetValidObjectTypes(GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
    // XP2 declaration 0x231b020
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GreatWorkSlotTypeHash;  // offset 0x18
    int32 m_NonUniquePersonTourism;  // offset 0x1c
    int32 m_NonUniquePersonYield;  // offset 0x20
    int32 m_NumSlots;  // offset 0x24
    int32 m_ThemingTourismMultiplier;  // offset 0x28
    int32 m_ThemingYieldMultiplier;  // offset 0x2c
    String::Basic m_BuildingType;  // offset 0x30
    String::Basic m_GreatWorkSlotType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ThemingBonusDescription;  // offset 0x40
    bool m_ThemingSameEras : 1;  // offset 0x50
    bool m_ThemingSameObjectType : 1;  // offset 0x50
    bool m_ThemingUniqueCivs : 1;  // offset 0x50
    bool m_ThemingUniquePerson : 1;  // offset 0x50
    GameCore::Definition::GreatWorkObjectTypeReferenceCollection m_ValidObjectTypes;  // offset 0x58
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatWorkCollectionBuilder
namespace GameCore::Definition {
class Building_GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21edef0
    static GameCore::Definition::Building_GreatWork * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee0e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder
namespace GameCore::Definition {
class Building_GreatWorkValidObjectTypesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType> > {
public:
    // XP2 declaration 0x22876b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287760
    static void AssignProperty(GameCore::Definition::Building_GreatWork * building_GreatWork, GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
};
}
#endif // XP2 scaffold
