#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Month final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MonthTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_MonthType;
public:
    // XP2 declaration 0x223f480
    Month() = default;
    // XP2 declaration 0x227e130
    // XP2 declaration 0x227e160
    virtual ~Month();
    Month(const GameCore::Definition::Month &);
    Month(GameCore::Definition::Month &&);
    GameCore::Definition::Month & operator=(const GameCore::Definition::Month &);
    GameCore::Definition::Month & operator=(GameCore::Definition::Month &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f4e0
    void SetDatabaseRowId(int32 rowId);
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
    const char * GetMonthType() const;
    uint32 GetMonthTypeHash() const;
    // XP2 declaration 0x2203400
    void SetMonthType(const char * monthType);
    // XP2 declaration 0x231d090
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
