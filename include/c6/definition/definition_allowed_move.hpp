#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AllowedMove
namespace GameCore::Definition {
class AllowedMove : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221ab0
    AllowedMove();
    // XP2 declaration 0x2278650
    // XP2 declaration 0x2278680
    virtual ~AllowedMove();  // virtual slot 0
    // No separate body
    AllowedMove(const GameCore::Definition::AllowedMove &);
    // No separate body
    AllowedMove(GameCore::Definition::AllowedMove &&);
    // No separate body
    GameCore::Definition::AllowedMove & operator=(const GameCore::Definition::AllowedMove &);
    // No separate body
    GameCore::Definition::AllowedMove & operator=(GameCore::Definition::AllowedMove &&);
    // XP2 declaration 0x2113cf0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221af0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2113ce0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22aadb0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x215ab70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ac80
    const char * GetTypeName() const;
    // No separate body
    const char * GetAllowedMoveType() const;
    // No separate body
    uint32 GetAllowedMoveTypeHash() const;
    // XP2 declaration 0x21e9190
    void SetAllowedMoveType(const char * allowedMoveType);
    // No separate body
    bool IsIsHomeland() const;
    // XP2 declaration 0x2221b00
    void SetIsIsHomeland(bool isHomeland);
    // No separate body
    bool IsIsTactical() const;
    // XP2 declaration 0x2221b10
    void SetIsIsTactical(bool isTactical);
    // No separate body
    int32 GetValue() const;
    // XP2 declaration 0x2221b20
    void SetValue(int32 value);
    // XP2 declaration 0x231ac50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AllowedMoveTypeHash;  // offset 0x18
    int32 m_Value;  // offset 0x1c
    String::Basic m_AllowedMoveType;  // offset 0x20
    bool m_IsHomeland : 1;  // offset 0x28
    bool m_IsTactical : 1;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllowedMoveCollectionBuilder
namespace GameCore::Definition {
class AllowedMoveCollectionBuilder {
public:
    // XP2 declaration 0x21e91d0
    static GameCore::Definition::AllowedMove * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e92b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e92c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
