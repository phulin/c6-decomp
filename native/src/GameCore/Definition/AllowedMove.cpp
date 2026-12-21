#include "String/BasicT.inl"
#include "GameCore/Definition/AllowedMove.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2113ce0
uint32 GameCore::Definition::AllowedMove::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2113cf0
int32 GameCore::Definition::AllowedMove::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x215ab70
uint32 GameCore::Definition::AllowedMove::GetTypeHash() const {
    return m_AllowedMoveTypeHash;
}

// Linux XP2 RVA 0x2221af0
void GameCore::Definition::AllowedMove::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2221b00
void GameCore::Definition::AllowedMove::SetIsIsHomeland(bool isHomeland) {
    this->m_IsHomeland = isHomeland;
}

// Linux XP2 RVA 0x2221b10
void GameCore::Definition::AllowedMove::SetIsIsTactical(bool isTactical) {
    this->m_IsTactical = isTactical;
}

// Linux XP2 RVA 0x2221b20
void GameCore::Definition::AllowedMove::SetValue(int32 value) {
    this->m_Value = value;
}

// Linux XP2 RVA 0x22aadb0
void GameCore::Definition::AllowedMove::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9190
void AllowedMove::SetAllowedMoveType(const char * allowedMoveType) {
    if (allowedMoveType) {
        m_AllowedMoveType = allowedMoveType;
        m_AllowedMoveTypeHash = GameCore::Utilities::MakeHash(allowedMoveType);
    } else {
        m_AllowedMoveType.Empty();
        m_AllowedMoveTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ac50
void AllowedMove::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ac80
const char * AllowedMove::GetTypeName() const {
    return m_AllowedMoveType.c_str();
}

// Linux XP2 RVA 0x2221ab0
AllowedMove::AllowedMove() = default;

// Linux XP2 RVA 0x2278650
// Linux XP2 RVA 0x2278680
AllowedMove::~AllowedMove() = default;

} // namespace GameCore::Definition
