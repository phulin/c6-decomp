#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ImprovementType
namespace GameCore::Definition {
class GreatWork_ImprovementType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22392d0
    GreatWork_ImprovementType();
    // XP2 declaration 0x227cf90
    // XP2 declaration 0x227cfd0
    virtual ~GreatWork_ImprovementType();  // virtual slot 0
    // No separate body
    GreatWork_ImprovementType(const GameCore::Definition::GreatWork_ImprovementType &);
    // No separate body
    GreatWork_ImprovementType(GameCore::Definition::GreatWork_ImprovementType &&);
    // No separate body
    GameCore::Definition::GreatWork_ImprovementType & operator=(const GameCore::Definition::GreatWork_ImprovementType &);
    // No separate body
    GameCore::Definition::GreatWork_ImprovementType & operator=(GameCore::Definition::GreatWork_ImprovementType &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239350
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d9070
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d95a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c7d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetGreatWorkType() const;
    // No separate body
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fdd20
    void SetGreatWorkType(const char * greatWorkType);
    // No separate body
    const char * GetImprovementType() const;
    // No separate body
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x21fdd60
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x264cd90
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x21fdde0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231c7a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GreatWorkTypeHash;  // offset 0x18
    uint32 m_ImprovementTypeHash;  // offset 0x1c
    uint32 m_ResourceTypeHash;  // offset 0x20
    String::Basic m_GreatWorkType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ImprovementType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResourceType;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ImprovementTypeCollectionBuilder
namespace GameCore::Definition {
class GreatWork_ImprovementTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fde60
    static GameCore::Definition::GreatWork_ImprovementType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdf60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdf70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
