#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Visibility_XP2
namespace GameCore::Definition {
class Visibility_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22777d0
    Visibility_XP2();
    // XP2 declaration 0x2281d00
    // XP2 declaration 0x2281d30
    virtual ~Visibility_XP2();  // virtual slot 0
    // No separate body
    Visibility_XP2(const GameCore::Definition::Visibility_XP2 &);
    // No separate body
    Visibility_XP2(GameCore::Definition::Visibility_XP2 &&);
    // No separate body
    GameCore::Definition::Visibility_XP2 & operator=(const GameCore::Definition::Visibility_XP2 &);
    // No separate body
    GameCore::Definition::Visibility_XP2 & operator=(GameCore::Definition::Visibility_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277810
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23180e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2318610
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f350
    const char * GetTypeName() const;
    // No separate body
    bool IsEspionageViewAll() const;
    // XP2 declaration 0x2277820
    void SetIsEspionageViewAll(bool espionageViewAll);
    // No separate body
    bool IsEspionageViewCapital() const;
    // XP2 declaration 0x2277830
    void SetIsEspionageViewCapital(bool espionageViewCapital);
    // No separate body
    const char * GetVisibilityType() const;
    // No separate body
    uint32 GetVisibilityTypeHash() const;
    // XP2 declaration 0x221f0f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x231f320
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_VisibilityTypeHash;  // offset 0x18
    String::Basic m_VisibilityType;  // offset 0x20
    bool m_EspionageViewAll : 1;  // offset 0x28
    bool m_EspionageViewCapital : 1;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Visibility_XP2CollectionBuilder
namespace GameCore::Definition {
class Visibility_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221f130
    static GameCore::Definition::Visibility_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f1f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f200
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
