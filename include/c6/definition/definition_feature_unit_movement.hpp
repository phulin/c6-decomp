#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_UnitMovementCollectionBuilder
namespace GameCore::Definition {
class Feature_UnitMovementCollectionBuilder {
public:
    // XP2 declaration 0x21f95b0
    static GameCore::Definition::Feature_UnitMovement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9680
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_UnitMovement
namespace GameCore::Definition {
class Feature_UnitMovement : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2234dc0
    Feature_UnitMovement();
    // XP2 declaration 0x227bfa0
    // XP2 declaration 0x227bfd0
    virtual ~Feature_UnitMovement();  // virtual slot 0
    // No separate body
    Feature_UnitMovement(const GameCore::Definition::Feature_UnitMovement &);
    // No separate body
    Feature_UnitMovement(GameCore::Definition::Feature_UnitMovement &&);
    // No separate body
    GameCore::Definition::Feature_UnitMovement & operator=(const GameCore::Definition::Feature_UnitMovement &);
    // No separate body
    GameCore::Definition::Feature_UnitMovement & operator=(GameCore::Definition::Feature_UnitMovement &&);
    // XP2 declaration 0x22932a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234e00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cc240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cc770
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c000
    const char * GetTypeName() const;
    // XP2 declaration 0x2234e10
    void SetIsAllowDestination(bool allowDestination);
    // XP2 declaration 0x2234e20
    void SetIsAllowPassthrough(bool allowPassthrough);
    // No separate body
    const char * GetFeatureType() const;
    // No separate body
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9570
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x231bfd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_FeatureTypeHash;  // offset 0x18
    String::Basic m_FeatureType;  // offset 0x20
    bool m_AllowDestination : 1;  // offset 0x28
    bool m_AllowPassthrough : 1;  // offset 0x28
};
}
#endif // XP2 scaffold
