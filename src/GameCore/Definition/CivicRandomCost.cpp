#include "GameCore/Definition/CivicRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2229780
CivicRandomCost::CivicRandomCost() = default;

// Linux XP2 RVA 0x2279c80
// Linux XP2 RVA 0x2279cb0
CivicRandomCost::~CivicRandomCost() = default;

// Linux XP2 RVA 0x231b320
void CivicRandomCost::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22896a0
    [[nodiscard]] std::int32_t CivicRandomCost::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22b71e0
    void CivicRandomCost::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22896c0
    void CivicRandomCost::SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }

    // Linux XP2 RVA 0x21ef720
    void CivicRandomCost::SetCivicType(const char* value) {
        m_CivicType = value ? value : "";
    }

    // Linux XP2 RVA 0x297acc0
    [[nodiscard]] const Civic* CivicRandomCost::GetCivicReference() const { return m_CivicReference; }

    // Linux XP2 RVA 0x297ace0
    [[nodiscard]] std::int32_t CivicRandomCost::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x22297d0
    void CivicRandomCost::SetCost(std::int32_t value) { m_Cost = value; }

    // Linux XP2 RVA 0x22297c0
    void CivicRandomCost::SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

}
