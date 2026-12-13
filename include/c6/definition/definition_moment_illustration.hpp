#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::MomentIllustration
namespace GameCore::Definition {
class MomentIllustration : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223f390
    MomentIllustration();
    // XP2 declaration 0x227e080
    // XP2 declaration 0x227e0c0
    virtual ~MomentIllustration();  // virtual slot 0
    // No separate body
    MomentIllustration(const GameCore::Definition::MomentIllustration &);
    // No separate body
    MomentIllustration(GameCore::Definition::MomentIllustration &&);
    // No separate body
    GameCore::Definition::MomentIllustration & operator=(const GameCore::Definition::MomentIllustration &);
    // No separate body
    GameCore::Definition::MomentIllustration & operator=(GameCore::Definition::MomentIllustration &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f420
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e74d0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGameDataType() const;
    // XP2 declaration 0x2203180
    void SetGameDataType(const char * gameDataType);
    // No separate body
    const char * GetMomentDataType() const;
    // XP2 declaration 0x22031a0
    void SetMomentDataType(const char * momentDataType);
    // No separate body
    const char * GetMomentIllustrationType() const;
    // XP2 declaration 0x22031c0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // No separate body
    const char * GetTexture() const;
    // XP2 declaration 0x22031e0
    void SetTexture(const char * texture);
    // XP2 declaration 0x231d000
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GameDataType;  // offset 0x18
    String::Basic m_MomentDataType;  // offset 0x20
    String::Basic m_MomentIllustrationType;  // offset 0x28
    String::Basic m_Texture;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentIllustrationCollectionBuilder
namespace GameCore::Definition {
class MomentIllustrationCollectionBuilder {
public:
    // XP2 declaration 0x2203200
    static GameCore::Definition::MomentIllustration * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22032e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22032f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
