#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyScoreSource
namespace GameCore::Definition {
class EmergencyScoreSource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2231cf0
    EmergencyScoreSource();
    // XP2 declaration 0x227b670
    // XP2 declaration 0x227b6d0
    virtual ~EmergencyScoreSource();  // virtual slot 0
    // No separate body
    EmergencyScoreSource(const GameCore::Definition::EmergencyScoreSource &);
    // No separate body
    EmergencyScoreSource(GameCore::Definition::EmergencyScoreSource &&);
    // No separate body
    GameCore::Definition::EmergencyScoreSource & operator=(const GameCore::Definition::EmergencyScoreSource &);
    // No separate body
    GameCore::Definition::EmergencyScoreSource & operator=(GameCore::Definition::EmergencyScoreSource &&);
    // XP2 declaration 0x2290910
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2231df0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c7430
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c7960
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bd10
    const char * GetTypeName() const;
    // XP2 declaration 0x2938920  stock definition
    bool IsAttackedEnemyCity() const;
    // XP2 declaration 0x2231e00
    void SetIsAttackedEnemyCity(bool attackedEnemyCity);
    // XP2 declaration 0x272e9f0
    const char * GetDescription() const;
    // XP2 declaration 0x21f6ea0
    void SetDescription(const char * description);
    // No separate body
    const char * GetEmergencyType() const;
    // XP2 declaration 0x21d6100  stock definition
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6f00
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x2938a40  stock definition
    bool IsFromAtWar() const;
    // XP2 declaration 0x2231e20
    void SetIsFromAtWar(bool fromAtWar);
    // XP2 declaration 0x2938a50  stock definition
    bool IsFromBadCO2Footprint() const;
    // XP2 declaration 0x2231e40
    void SetIsFromBadCO2Footprint(bool fromBadCO2Footprint);
    // XP2 declaration 0x29389d0  stock definition
    const char * GetFromBuilding() const;
    // XP2 declaration 0x29393d0  stock definition
    uint32 GetFromBuildingHash() const;
    // XP2 declaration 0x21f6f40
    void SetFromBuilding(const char * fromBuilding);
    // XP2 declaration 0x2938950  stock definition
    bool IsFromCO2Footprint() const;
    // XP2 declaration 0x2231e60
    void SetIsFromCO2Footprint(bool fromCO2Footprint);
    // XP2 declaration 0x2938a00  stock definition
    const char * GetFromDistrict() const;
    // XP2 declaration 0x2939410  stock definition
    uint32 GetFromDistrictHash() const;
    // XP2 declaration 0x21f6fc0
    void SetFromDistrict(const char * fromDistrict);
    // XP2 declaration 0x2938940  stock definition
    bool IsFromFavor() const;
    // XP2 declaration 0x2231e80
    void SetIsFromFavor(bool fromFavor);
    // XP2 declaration 0x206de10  stock definition
    bool IsFromGold() const;
    // XP2 declaration 0x2231ea0
    void SetIsFromGold(bool fromGold);
    // XP2 declaration 0x2938960  stock definition
    const char * GetFromGreatPerson() const;
    // XP2 declaration 0x29393c0  stock definition
    uint32 GetFromGreatPersonHash() const;
    // XP2 declaration 0x21f7040
    void SetFromGreatPerson(const char * fromGreatPerson);
    // XP2 declaration 0x29388c0  stock definition
    const char * GetFromProject() const;
    // XP2 declaration 0x2939310  stock definition
    uint32 GetFromProjectHash() const;
    // XP2 declaration 0x21f70c0
    void SetFromProject(const char * fromProject);
    // XP2 declaration 0x2938a60  stock definition
    bool IsFromSacrificedUnitStrength() const;
    // XP2 declaration 0x2231ec0
    void SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength);
    // XP2 declaration 0x2938910  stock definition
    bool IsKilledEnemyUnit() const;
    // XP2 declaration 0x2231ee0
    void SetIsKilledEnemyUnit(bool killedEnemyUnit);
    // XP2 declaration 0x29388f0  stock definition
    bool IsMilitaryInEnemyTerritory() const;
    // XP2 declaration 0x2231f00
    void SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory);
    // XP2 declaration 0x2938930  stock definition
    bool IsReligionAttackedEnemy() const;
    // XP2 declaration 0x2231f20
    void SetIsReligionAttackedEnemy(bool religionAttackedEnemy);
    // XP2 declaration 0x2938a30  stock definition
    bool IsReligiousInEnemyTerritory() const;
    // XP2 declaration 0x2231f40
    void SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory);
    // XP2 declaration 0x2938900  stock definition
    bool IsReligiousUnitsInEnemyTerritory() const;
    // XP2 declaration 0x2231f60
    void SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory);
    // XP2 declaration 0x2939320  stock definition
    int32 GetScoreAmount() const;
    // XP2 declaration 0x2231f80
    void SetScoreAmount(int32 scoreAmount);
    // No separate body
    const char * GetScoreSourceType() const;
    // No separate body
    uint32 GetScoreSourceTypeHash() const;
    // XP2 declaration 0x21f7140
    void SetScoreSourceType(const char * scoreSourceType);
    // No separate body
    bool IsSpreadReligion() const;
    // XP2 declaration 0x2231f90
    void SetIsSpreadReligion(bool spreadReligion);
    // XP2 declaration 0x231bce0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_EmergencyTypeHash;  // offset 0x18
    uint32 m_FromBuildingHash;  // offset 0x1c
    uint32 m_FromDistrictHash;  // offset 0x20
    uint32 m_FromGreatPersonHash;  // offset 0x24
    uint32 m_FromProjectHash;  // offset 0x28
    uint32 m_ScoreSourceTypeHash;  // offset 0x2c
    int32 m_ScoreAmount;  // offset 0x30
    String::Basic m_EmergencyType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_FromBuilding;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_FromDistrict;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_FromGreatPerson;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_FromProject;  // offset 0x80
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ScoreSourceType;  // offset 0x90
    bool m_AttackedEnemyCity : 1;  // offset 0xa0
    bool m_FromAtWar : 1;  // offset 0xa0
    bool m_FromBadCO2Footprint : 1;  // offset 0xa0
    bool m_FromCO2Footprint : 1;  // offset 0xa0
    bool m_FromFavor : 1;  // offset 0xa0
    bool m_FromGold : 1;  // offset 0xa0
    bool m_FromSacrificedUnitStrength : 1;  // offset 0xa0
    bool m_KilledEnemyUnit : 1;  // offset 0xa0
    bool m_MilitaryInEnemyTerritory : 1;  // offset 0xa1
    bool m_ReligionAttackedEnemy : 1;  // offset 0xa1
    bool m_ReligiousInEnemyTerritory : 1;  // offset 0xa1
    bool m_ReligiousUnitsInEnemyTerritory : 1;  // offset 0xa1
    bool m_SpreadReligion : 1;  // offset 0xa1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyScoreSourceCollectionBuilder
namespace GameCore::Definition {
class EmergencyScoreSourceCollectionBuilder {
public:
    // XP2 declaration 0x21f71c0
    static GameCore::Definition::EmergencyScoreSource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7550
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7560
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
