#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Distribution
namespace GameCore::Definition {
class Resource_Distribution : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226c8e0
    Resource_Distribution();
    // XP2 declaration 0x227fe20
    virtual ~Resource_Distribution();  // virtual slot 0
    // No separate body
    Resource_Distribution(const GameCore::Definition::Resource_Distribution &);
    // No separate body
    Resource_Distribution(GameCore::Definition::Resource_Distribution &&);
    // No separate body
    GameCore::Definition::Resource_Distribution & operator=(const GameCore::Definition::Resource_Distribution &);
    // No separate body
    GameCore::Definition::Resource_Distribution & operator=(GameCore::Definition::Resource_Distribution &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c900
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fe4f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    int32 GetAverage() const;
    // XP2 declaration 0x226c910
    void SetAverage(int32 average);
    // No separate body
    int32 GetContinents() const;
    // XP2 declaration 0x226c920
    void SetContinents(int32 continents);
    // No separate body
    int32 GetPercentAdjusted() const;
    // XP2 declaration 0x226c930
    void SetPercentAdjusted(int32 percentAdjusted);
    // No separate body
    int32 GetPlentiful() const;
    // XP2 declaration 0x226c940
    void SetPlentiful(int32 plentiful);
    // No separate body
    int32 GetScarce() const;
    // XP2 declaration 0x226c950
    void SetScarce(int32 scarce);
    // XP2 declaration 0x231de90
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Average;  // offset 0x18
    int32 m_Continents;  // offset 0x1c
    int32 m_PercentAdjusted;  // offset 0x20
    int32 m_Plentiful;  // offset 0x24
    int32 m_Scarce;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_DistributionCollectionBuilder
namespace GameCore::Definition {
class Resource_DistributionCollectionBuilder {
public:
    // XP2 declaration 0x2215cb0
    static GameCore::Definition::Resource_Distribution * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215da0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215db0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
