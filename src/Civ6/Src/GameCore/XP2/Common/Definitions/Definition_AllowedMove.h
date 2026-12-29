#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AllowedMove; }

namespace GameCore::Definition {

class AllowedMoveCollectionBuilder {
public:
    // XP2 declaration 0x21e91d0
    static GameCore::Definition::AllowedMove * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e92b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e92c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AllowedMove::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::AllowedMove::GetTypeHash() const {
    return m_AllowedMoveTypeHash;
}
inline void GameCore::Definition::AllowedMove::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AllowedMove::SetIsIsHomeland(bool isHomeland) {
    this->m_IsHomeland = isHomeland;
}
inline void GameCore::Definition::AllowedMove::SetIsIsTactical(bool isTactical) {
    this->m_IsTactical = isTactical;
}
inline void GameCore::Definition::AllowedMove::SetValue(int32 value) {
    this->m_Value = value;
}
inline void GameCore::Definition::AllowedMove::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void AllowedMove::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * AllowedMove::GetTypeName() const {
    return m_AllowedMoveType.c_str();
}
}

// Linux XP2 RVA 0x2113cf0
inline int32 GameCore::Definition::AllowedMove::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
