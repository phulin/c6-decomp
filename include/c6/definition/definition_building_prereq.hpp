#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereq
namespace GameCore::Definition {
class BuildingPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22269d0
    BuildingPrereq();
    // XP2 declaration 0x2279400
    // XP2 declaration 0x2279430
    virtual ~BuildingPrereq();  // virtual slot 0
    // No separate body
    BuildingPrereq(const GameCore::Definition::BuildingPrereq &);
    // No separate body
    BuildingPrereq(GameCore::Definition::BuildingPrereq &&);
    // No separate body
    GameCore::Definition::BuildingPrereq & operator=(const GameCore::Definition::BuildingPrereq &);
    // No separate body
    GameCore::Definition::BuildingPrereq & operator=(GameCore::Definition::BuildingPrereq &&);
    // XP2 declaration 0x22874a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2226a30
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b4550
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuilding() const;
    // XP2 declaration 0x21ed800
    void SetBuilding(const char * building);
    // No separate body
    const char * GetPrereqBuilding() const;
    // XP2 declaration 0x21ed820
    void SetPrereqBuilding(const char * prereqBuilding);
    // No separate body
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x22874c0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // No separate body
    const GameCore::Definition::Building * GetPrereqBuildingReference() const;
    // XP2 declaration 0x22874f0
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    // XP2 declaration 0x231b160
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Building;  // offset 0x18
    String::Basic m_PrereqBuilding;  // offset 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x28
    const GameCore::Definition::Building * m_PrereqBuildingReference;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287470
    static const char * GetPropertySql();
    // XP2 declaration 0x22874b0
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqCollectionBuilder
namespace GameCore::Definition {
class BuildingPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ed840
    static GameCore::Definition::BuildingPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed8e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed8f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22874d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22874e0
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};
}
#endif // XP2 scaffold
