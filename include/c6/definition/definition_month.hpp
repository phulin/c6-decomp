#pragma once

#include "c6/definition/definition_i_properties.hpp"

// GameCore::Definition::Month
namespace GameCore::Definition {
class Month : public GameCore::Definition::IProperties {
public:
#if 0 // XP2 scaffold
    // XP2 declaration 0x223f480
    Month();
    // XP2 declaration 0x227e130
    // XP2 declaration 0x227e160
    virtual ~Month();  // virtual slot 0
    // No separate body
    Month(const GameCore::Definition::Month &);
    // No separate body
    Month(GameCore::Definition::Month &&);
    // No separate body
    GameCore::Definition::Month & operator=(const GameCore::Definition::Month &);
    // No separate body
    GameCore::Definition::Month & operator=(GameCore::Definition::Month &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f4e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8020
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e8550
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d0c0
    const char * GetTypeName() const;
    // XP2 declaration 0x29651a0
    const char * GetDescription() const;
    // XP2 declaration 0x22033e0
    void SetDescription(const char * description);
    // No separate body
    const char * GetMonthType() const;
    // No separate body
    uint32 GetMonthTypeHash() const;
    // XP2 declaration 0x2203400
    void SetMonthType(const char * monthType);
    // XP2 declaration 0x231d090
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MonthTypeHash;  // offset 0x18
    String::Basic m_Description;  // offset 0x20
    String::Basic m_MonthType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::MonthCollectionBuilder
namespace GameCore::Definition {
class MonthCollectionBuilder {
public:
    // XP2 declaration 0x2203440
    static GameCore::Definition::Month * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22034e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22034f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
