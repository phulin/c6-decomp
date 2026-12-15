#include "GameCore/Definition/Month.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22033e0
void Month::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2203400
void Month::SetMonthType(const char* monthType) {
    m_MonthType = monthType ? monthType : "";
    m_MonthTypeHash = monthType ? GameCore::Utilities::MakeHash(monthType) : 0;
}

// Linux XP2 RVA 0x223f480
Month::Month() = default;

// Linux XP2 RVA 0x227e130
// Linux XP2 RVA 0x227e160
Month::~Month() = default;

// Linux XP2 RVA 0x231d090
void Month::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d0c0
const char* Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
const char* Month::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223f4e0
    void Month::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e8020
    void Month::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22e8550
    [[nodiscard]] std::uint32_t Month::GetTypeHash() const { return m_MonthTypeHash; }

}
