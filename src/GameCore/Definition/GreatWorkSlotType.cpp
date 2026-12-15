#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc40
void GreatWorkSlotType::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? GameCore::Utilities::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x2239280
GreatWorkSlotType::GreatWorkSlotType() = default;

// Linux XP2 RVA 0x227cf40
// Linux XP2 RVA 0x227cf70
GreatWorkSlotType::~GreatWorkSlotType() = default;

// Linux XP2 RVA 0x231c8e0
void GreatWorkSlotType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c910
const char* GreatWorkSlotType::GetTypeName() const {
    return m_GreatWorkSlotType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22969d0
    [[nodiscard]] std::int32_t GreatWorkSlotType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22392c0
    void GreatWorkSlotType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22db1e0
    void GreatWorkSlotType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x205ae00
    [[nodiscard]] std::uint32_t GreatWorkSlotType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22db710
    [[nodiscard]] std::uint32_t GreatWorkSlotType::GetTypeHash() const { return m_GreatWorkSlotTypeHash; }

}
