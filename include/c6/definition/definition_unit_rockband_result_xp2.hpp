#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RockbandResult_XP2
namespace GameCore::Definition {
class Unit_RockbandResult_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2277320
    Unit_RockbandResult_XP2();
    // XP2 declaration 0x2281b80
    // XP2 declaration 0x2281bc0
    virtual ~Unit_RockbandResult_XP2();  // virtual slot 0
    // No separate body
    Unit_RockbandResult_XP2(const GameCore::Definition::Unit_RockbandResult_XP2 &);
    // No separate body
    Unit_RockbandResult_XP2(GameCore::Definition::Unit_RockbandResult_XP2 &&);
    // No separate body
    GameCore::Definition::Unit_RockbandResult_XP2 & operator=(const GameCore::Definition::Unit_RockbandResult_XP2 &);
    // No separate body
    GameCore::Definition::Unit_RockbandResult_XP2 & operator=(GameCore::Definition::Unit_RockbandResult_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22773a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295e1e0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2310d10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2311240  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ede0
    const char * GetTypeName() const;
    // XP2 declaration 0x2bf3c70  stock definition
    int32 GetAlbumSales() const;
    // XP2 declaration 0x22773b0
    void SetAlbumSales(int32 albumSales);
    // XP2 declaration 0x2bf3d70  stock definition
    int32 GetBaseProbability() const;
    // XP2 declaration 0x22773c0
    void SetBaseProbability(int32 baseProbability);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221e730
    void SetDescription(const char * description);
    // XP2 declaration 0x2bf3d40  stock definition
    bool IsDies() const;
    // XP2 declaration 0x22773d0
    void SetIsDies(bool dies);
    // XP2 declaration 0x2bf3c90  stock definition
    bool IsExtraPromotion() const;
    // XP2 declaration 0x22773e0
    void SetIsExtraPromotion(bool extraPromotion);
    // XP2 declaration 0x2bf3ca0  stock definition
    bool IsGainsLevel() const;
    // XP2 declaration 0x22773f0
    void SetIsGainsLevel(bool gainsLevel);
    // XP2 declaration 0x295e350
    const char * GetName() const;
    // XP2 declaration 0x221e750
    void SetName(const char * name);
    // No separate body
    int32 GetPerformanceStars() const;
    // XP2 declaration 0x2277400
    void SetPerformanceStars(int32 performanceStars);
    // No separate body
    const char * GetResultType() const;
    // No separate body
    uint32 GetResultTypeHash() const;
    // XP2 declaration 0x221e770
    void SetResultType(const char * resultType);
    // XP2 declaration 0x2dca8e0  stock definition
    int32 GetTourismBomb() const;
    // XP2 declaration 0x2277410
    void SetTourismBomb(int32 tourismBomb);
    // XP2 declaration 0x231edb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ResultTypeHash;  // offset 0x18
    int32 m_AlbumSales;  // offset 0x1c
    int32 m_BaseProbability;  // offset 0x20
    int32 m_PerformanceStars;  // offset 0x24
    int32 m_TourismBomb;  // offset 0x28
    String::Basic m_Description;  // offset 0x30
    String::Basic m_Name;  // offset 0x38
    String::Basic m_ResultType;  // offset 0x40
    bool m_Dies : 1;  // offset 0x48
    bool m_ExtraPromotion : 1;  // offset 0x48
    bool m_GainsLevel : 1;  // offset 0x48
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder
namespace GameCore::Definition {
class Unit_RockbandResult_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221e7b0
    static GameCore::Definition::Unit_RockbandResult_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e940
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e950
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
