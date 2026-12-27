#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AllowedMove final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AllowedMoveTypeHash;
    int32 m_Value;
    ::String::Basic m_AllowedMoveType;
    bool m_IsHomeland : 1;
    bool m_IsTactical : 1;
public:
    // XP2 declaration 0x2221ab0
    AllowedMove() = default;
    // XP2 declaration 0x2278650
    // XP2 declaration 0x2278680
    virtual ~AllowedMove();
    AllowedMove(const GameCore::Definition::AllowedMove &);
    AllowedMove(GameCore::Definition::AllowedMove &&);
    GameCore::Definition::AllowedMove & operator=(const GameCore::Definition::AllowedMove &);
    GameCore::Definition::AllowedMove & operator=(GameCore::Definition::AllowedMove &&);
    // XP2 declaration 0x2113cf0
    int32 GetDatabaseRowId() const noexcept;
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
    const char * GetAllowedMoveType() const;
    uint32 GetAllowedMoveTypeHash() const;
    // XP2 declaration 0x21e9190
    void SetAllowedMoveType(const char * allowedMoveType);
    bool IsIsHomeland() const;
    // XP2 declaration 0x2221b00
    void SetIsIsHomeland(bool isHomeland);
    bool IsIsTactical() const;
    // XP2 declaration 0x2221b10
    void SetIsIsTactical(bool isTactical);
    int32 GetValue() const;
    // XP2 declaration 0x2221b20
    void SetValue(int32 value);
    // XP2 declaration 0x231ac50
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
