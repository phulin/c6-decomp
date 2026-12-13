#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::MomentIllustrationType
namespace GameCore::Definition {
class MomentIllustrationType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223f430
    MomentIllustrationType();
    // XP2 declaration 0x227e0e0
    // XP2 declaration 0x227e110
    virtual ~MomentIllustrationType();  // virtual slot 0
    // No separate body
    MomentIllustrationType(const GameCore::Definition::MomentIllustrationType &);
    // No separate body
    MomentIllustrationType(GameCore::Definition::MomentIllustrationType &&);
    // No separate body
    GameCore::Definition::MomentIllustrationType & operator=(const GameCore::Definition::MomentIllustrationType &);
    // No separate body
    GameCore::Definition::MomentIllustrationType & operator=(GameCore::Definition::MomentIllustrationType &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f470
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e77f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e7d20
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d060
    const char * GetTypeName() const;
    // No separate body
    const char * GetMomentIllustrationType() const;
    // No separate body
    uint32 GetMomentIllustrationTypeHash() const;
    // XP2 declaration 0x2203300
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x231d030
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MomentIllustrationTypeHash;  // offset 0x18
    String::Basic m_MomentIllustrationType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentIllustrationTypeCollectionBuilder
namespace GameCore::Definition {
class MomentIllustrationTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203340
    static GameCore::Definition::MomentIllustrationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22033c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22033d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
