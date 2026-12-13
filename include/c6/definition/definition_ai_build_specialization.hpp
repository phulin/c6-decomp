#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecialization
namespace GameCore::Definition {
class AiBuildSpecialization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22211a0
    AiBuildSpecialization();
    // XP2 declaration 0x2278390
    // XP2 declaration 0x22783d0
    virtual ~AiBuildSpecialization();  // virtual slot 0
    // No separate body
    AiBuildSpecialization(const GameCore::Definition::AiBuildSpecialization &);
    // No separate body
    AiBuildSpecialization(GameCore::Definition::AiBuildSpecialization &&);
    // No separate body
    GameCore::Definition::AiBuildSpecialization & operator=(const GameCore::Definition::AiBuildSpecialization &);
    // No separate body
    GameCore::Definition::AiBuildSpecialization & operator=(GameCore::Definition::AiBuildSpecialization &&);
    // XP2 declaration 0x210ad60
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221220
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210ad50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8450
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetBuildingYield() const;
    // XP2 declaration 0x21e8510
    void SetBuildingYield(const char * buildingYield);
    // No separate body
    bool IsIncludeDefense() const;
    // XP2 declaration 0x2221230
    void SetIsIncludeDefense(bool includeDefense);
    // No separate body
    bool IsIncludeMilitaryUnits() const;
    // XP2 declaration 0x2221240
    void SetIsIncludeMilitaryUnits(bool includeMilitaryUnits);
    // No separate body
    bool IsIncludePopulation() const;
    // XP2 declaration 0x2221250
    void SetIsIncludePopulation(bool includePopulation);
    // No separate body
    bool IsIncludeTradeUnits() const;
    // XP2 declaration 0x2221260
    void SetIsIncludeTradeUnits(bool includeTradeUnits);
    // No separate body
    const char * GetPrioritizationYield() const;
    // XP2 declaration 0x21e8570
    void SetPrioritizationYield(const char * prioritizationYield);
    // No separate body
    int32 GetPriorityOffset() const;
    // XP2 declaration 0x2221270
    void SetPriorityOffset(int32 priorityOffset);
    // No separate body
    const char * GetSpecializationType() const;
    // XP2 declaration 0x21e8590
    void SetSpecializationType(const char * specializationType);
    // No separate body
    const GameCore::Definition::Yield * GetPriorityReference() const;
    // XP2 declaration 0x2282e70
    void SetPriorityReference(const GameCore::Definition::Yield * priorityReference);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2282ea0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231aa50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_PriorityOffset;  // offset 0x18
    String::Basic m_PrioritizationYield;  // offset 0x20
    String::Basic m_SpecializationType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_BuildingYield;  // offset 0x30
    bool m_IncludeDefense : 1;  // offset 0x40
    bool m_IncludeMilitaryUnits : 1;  // offset 0x40
    bool m_IncludePopulation : 1;  // offset 0x40
    bool m_IncludeTradeUnits : 1;  // offset 0x40
    const GameCore::Definition::Yield * m_PriorityReference;  // offset 0x48
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecializationCollectionBuilder
namespace GameCore::Definition {
class AiBuildSpecializationCollectionBuilder {
public:
    // XP2 declaration 0x21e85b0
    static GameCore::Definition::AiBuildSpecialization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8740
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder
namespace GameCore::Definition {
class AiBuildSpecializationPriorityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e30
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e60
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder
namespace GameCore::Definition {
class AiBuildSpecializationYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e90
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
