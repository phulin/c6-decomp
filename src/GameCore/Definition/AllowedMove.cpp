#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9190
void AllowedMove::SetAllowedMoveType(const char* allowedMoveType) {
    m_AllowedMoveType = allowedMoveType ? allowedMoveType : "";
    m_AllowedMoveTypeHash = allowedMoveType ? GameCore::Utilities::MakeHash(allowedMoveType) : 0;
}

// Linux XP2 RVA 0x2221ab0
AllowedMove::AllowedMove() = default;

// Linux XP2 RVA 0x2278650
// Linux XP2 RVA 0x2278680
AllowedMove::~AllowedMove() = default;

// Linux XP2 RVA 0x231ac50
void AllowedMove::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ac80
const char* AllowedMove::GetTypeName() const {
    return m_AllowedMoveType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2113cf0
    [[nodiscard]] std::int32_t AllowedMove::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2221af0
    void AllowedMove::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2113ce0
    [[nodiscard]] std::uint32_t AllowedMove::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22aadb0
    void AllowedMove::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x215ab70
    [[nodiscard]] std::uint32_t AllowedMove::GetTypeHash() const { return m_AllowedMoveTypeHash; }

    // Linux XP2 RVA 0x2221b00
    void AllowedMove::SetIsIsHomeland(bool isHomeland) { m_IsHomeland = isHomeland; }

    // Linux XP2 RVA 0x2221b10
    void AllowedMove::SetIsIsTactical(bool isTactical) { m_IsTactical = isTactical; }

    // Linux XP2 RVA 0x2221b20
    void AllowedMove::SetValue(std::int32_t value) { m_Value = value; }

}
