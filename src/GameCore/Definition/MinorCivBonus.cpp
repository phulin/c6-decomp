#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202740
void MinorCivBonus::SetMinorCivBonusType(const char* minorCivBonusType) {
    m_MinorCivBonusType = minorCivBonusType ? minorCivBonusType : "";
    m_MinorCivBonusTypeHash = minorCivBonusType ? GameCore::Utilities::MakeHash(minorCivBonusType) : 0;
}

// Linux XP2 RVA 0x2202780
void MinorCivBonus::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223ecc0
MinorCivBonus::MinorCivBonus() = default;

// Linux XP2 RVA 0x227df30
// Linux XP2 RVA 0x227df60
MinorCivBonus::~MinorCivBonus() = default;

// Linux XP2 RVA 0x231cf00
void MinorCivBonus::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295e370
const char* MinorCivBonus::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223ed20
    void MinorCivBonus::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e5c80
    void MinorCivBonus::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2c606f0
    [[nodiscard]] const char* MinorCivBonus::GetMinorCivBonusType() const { return m_MinorCivBonusType.c_str(); }

    // Linux XP2 RVA 0x231cf30
    [[nodiscard]] const char* MinorCivBonus::GetTypeName() const { return m_MinorCivBonusType.c_str(); }

    // Linux XP2 RVA 0x20e9ef0
    [[nodiscard]] std::uint32_t MinorCivBonus::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2c607a0
    [[nodiscard]] std::uint32_t MinorCivBonus::GetMinorCivBonusTypeHash() const { return m_MinorCivBonusTypeHash; }

    // Linux XP2 RVA 0x20e95c0
    [[nodiscard]] std::uint32_t MinorCivBonus::GetTypeHash() const { return m_MinorCivBonusTypeHash; }

}
