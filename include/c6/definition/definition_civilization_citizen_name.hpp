#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCitizenName
namespace GameCore::Definition {
class CivilizationCitizenName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222a420
    CivilizationCitizenName();
    // XP2 declaration 0x2279fb0
    // XP2 declaration 0x2279fe0
    virtual ~CivilizationCitizenName();  // virtual slot 0
    // No separate body
    CivilizationCitizenName(const GameCore::Definition::CivilizationCitizenName &);
    // No separate body
    CivilizationCitizenName(GameCore::Definition::CivilizationCitizenName &&);
    // No separate body
    GameCore::Definition::CivilizationCitizenName & operator=(const GameCore::Definition::CivilizationCitizenName &);
    // No separate body
    GameCore::Definition::CivilizationCitizenName & operator=(GameCore::Definition::CivilizationCitizenName &&);
    // XP2 declaration 0x22897a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a480
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b7d00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x29b3710  stock definition
    const char * GetCitizenName() const;
    // XP2 declaration 0x21efc90
    void SetCitizenName(const char * citizenName);
    // No separate body
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21efcb0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2b557c0  stock definition
    bool IsFemale() const;
    // XP2 declaration 0x222a490
    void SetIsFemale(bool female);
    // XP2 declaration 0x2b557d0  stock definition
    bool IsModern() const;
    // XP2 declaration 0x222a4a0
    void SetIsModern(bool modern);
    // XP2 declaration 0x231b390
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CitizenName;  // offset 0x18
    String::Basic m_CivilizationType;  // offset 0x20
    bool m_Female : 1;  // offset 0x28
    bool m_Modern : 1;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCitizenNameCollectionBuilder
namespace GameCore::Definition {
class CivilizationCitizenNameCollectionBuilder {
public:
    // XP2 declaration 0x21efcd0
    static GameCore::Definition::CivilizationCitizenName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21efdc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
