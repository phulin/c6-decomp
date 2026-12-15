#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e490
void Unit_MODE::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2277230
Unit_MODE::Unit_MODE() = default;

// Linux XP2 RVA 0x2281ae0
// Linux XP2 RVA 0x2281b10
Unit_MODE::~Unit_MODE() = default;

// Linux XP2 RVA 0x231ed20
void Unit_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ed50
const char* Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2277270
    void Unit_MODE::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23101f0
    void Unit_MODE::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2277280
    void Unit_MODE::SetActionCharges(std::int32_t actionCharges) { m_ActionCharges = actionCharges; }

    // Linux XP2 RVA 0x21d64a0
    [[nodiscard]] std::int32_t Unit_MODE::GetActionCharges() const { return m_ActionCharges; }

    // Linux XP2 RVA 0x21d7440
    [[nodiscard]] std::uint32_t Unit_MODE::GetTypeHash() const { return m_UnitTypeHash; }

}
