#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuilding
namespace GameCore::Definition {
class StartingBuilding : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226f5c0
    StartingBuilding();
    // XP2 declaration 0x22806d0
    // XP2 declaration 0x2280710
    virtual ~StartingBuilding();  // virtual slot 0
    // No separate body
    StartingBuilding(const GameCore::Definition::StartingBuilding &);
    // No separate body
    StartingBuilding(GameCore::Definition::StartingBuilding &&);
    // No separate body
    GameCore::Definition::StartingBuilding & operator=(const GameCore::Definition::StartingBuilding &);
    // No separate body
    GameCore::Definition::StartingBuilding & operator=(GameCore::Definition::StartingBuilding &&);
    // XP2 declaration 0x2286010
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226f650
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307c30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuilding() const;
    // XP2 declaration 0x2218740
    void SetBuilding(const char * building);
    // No separate body
    const char * GetDistrict() const;
    // XP2 declaration 0x2218760
    void SetDistrict(const char * district);
    // No separate body
    const char * GetEra() const;
    // XP2 declaration 0x22187c0
    void SetEra(const char * era);
    // No separate body
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x22187e0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2b2c6a0  stock definition
    bool IsMinorOnly() const;
    // XP2 declaration 0x226f660
    void SetIsMinorOnly(bool minorOnly);
    // XP2 declaration 0x2b2c670  stock definition
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x23211d0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2b2c690  stock definition
    const GameCore::Definition::Difficulty * GetDifficultyReference() const;
    // XP2 declaration 0x2321200
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x2b2c680  stock definition
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2321230
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321260
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e680
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Building;  // offset 0x18
    String::Basic m_Era;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_District;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinDifficulty;  // offset 0x38
    bool m_MinorOnly : 1;  // offset 0x48
    const GameCore::Definition::Building * m_BuildingReference;  // offset 0x50
    const GameCore::Definition::Difficulty * m_DifficultyReference;  // offset 0x58
    const GameCore::Definition::District * m_DistrictReference;  // offset 0x60
    const GameCore::Definition::Era * m_EraReference;  // offset 0x68
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211c0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingCollectionBuilder
namespace GameCore::Definition {
class StartingBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2218840
    static GameCore::Definition::StartingBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218980
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218990
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBuildingDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211f0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBuildingDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321210
    static const char * GetPropertySql();
    // XP2 declaration 0x2321220
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingEraReferencePropertyBuilder
namespace GameCore::Definition {
class StartingBuildingEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321240
    static const char * GetPropertySql();
    // XP2 declaration 0x2321250
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold
