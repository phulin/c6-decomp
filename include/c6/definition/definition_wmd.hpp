#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::WMD
namespace GameCore::Definition {
class WMD : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22778d0
    WMD();
    // XP2 declaration 0x2281da0
    // XP2 declaration 0x2281dd0
    virtual ~WMD();  // virtual slot 0
    // No separate body
    WMD(const GameCore::Definition::WMD &);
    // No separate body
    WMD(GameCore::Definition::WMD &&);
    // No separate body
    GameCore::Definition::WMD & operator=(const GameCore::Definition::WMD &);
    // No separate body
    GameCore::Definition::WMD & operator=(GameCore::Definition::WMD &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277930
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e3280
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2319960
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2319e90
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e3270
    const char * GetTypeName() const;
    // XP2 declaration 0x28e0df0
    bool IsAffectBuildings() const;
    // XP2 declaration 0x2277940
    void SetIsAffectBuildings(bool affectBuildings);
    // XP2 declaration 0x28e0e00
    bool IsAffectImprovements() const;
    // XP2 declaration 0x2277950
    void SetIsAffectImprovements(bool affectImprovements);
    // XP2 declaration 0x28e0de0
    bool IsAffectPopulation() const;
    // XP2 declaration 0x2277960
    void SetIsAffectPopulation(bool affectPopulation);
    // No separate body
    bool IsAffectResources() const;
    // XP2 declaration 0x2277970
    void SetIsAffectResources(bool affectResources);
    // XP2 declaration 0x28e0e10
    bool IsAffectRoutes() const;
    // XP2 declaration 0x2277980
    void SetIsAffectRoutes(bool affectRoutes);
    // XP2 declaration 0x28e0e20
    bool IsAffectUnits() const;
    // XP2 declaration 0x2277990
    void SetIsAffectUnits(bool affectUnits);
    // XP2 declaration 0x20df540
    int32 GetBlastRadius() const;
    // XP2 declaration 0x22779a0
    void SetBlastRadius(int32 blastRadius);
    // XP2 declaration 0x28e0e90
    int32 GetFalloutDuration() const;
    // XP2 declaration 0x22779b0
    void SetFalloutDuration(int32 falloutDuration);
    // XP2 declaration 0x281fc30
    int32 GetICBMStrikeRange() const;
    // XP2 declaration 0x22779c0
    void SetICBMStrikeRange(int32 iCBMStrikeRange);
    // XP2 declaration 0x2b9cdd0
    int32 GetMaintenance() const;
    // XP2 declaration 0x22779d0
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x295c090
    const char * GetName() const;
    // XP2 declaration 0x221f370
    void SetName(const char * name);
    // No separate body
    const char * GetWeaponType() const;
    // No separate body
    uint32 GetWeaponTypeHash() const;
    // XP2 declaration 0x221f390
    void SetWeaponType(const char * weaponType);
    // XP2 declaration 0x231f440
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_WeaponTypeHash;  // offset 0x18
    int32 m_BlastRadius;  // offset 0x1c
    int32 m_FalloutDuration;  // offset 0x20
    int32 m_ICBMStrikeRange;  // offset 0x24
    int32 m_Maintenance;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
    String::Basic m_WeaponType;  // offset 0x38
    bool m_AffectBuildings : 1;  // offset 0x40
    bool m_AffectImprovements : 1;  // offset 0x40
    bool m_AffectPopulation : 1;  // offset 0x40
    bool m_AffectResources : 1;  // offset 0x40
    bool m_AffectRoutes : 1;  // offset 0x40
    bool m_AffectUnits : 1;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::WMDCollectionBuilder
namespace GameCore::Definition {
class WMDCollectionBuilder {
public:
    // XP2 declaration 0x221f3d0
    static GameCore::Definition::WMD * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f590
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f5a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
