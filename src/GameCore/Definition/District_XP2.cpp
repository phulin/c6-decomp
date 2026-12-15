#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5be0
void District_XP2::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? GameCore::Utilities::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x2230e30
District_XP2::District_XP2() = default;

// Linux XP2 RVA 0x227b2d0
// Linux XP2 RVA 0x227b300
District_XP2::~District_XP2() = default;

// Linux XP2 RVA 0x231bb00
void District_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bb30
const char* District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2230e70
    void District_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c4570
    void District_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2230e80
    void District_XP2::SetAttackRange(std::int32_t attackRange) { m_AttackRange = attackRange; }

    // Linux XP2 RVA 0x2230e90
    void District_XP2::SetIsCanal(bool canal) { m_Canal = canal; }

    // Linux XP2 RVA 0x2230ea0
    void District_XP2::SetIsOnePerRiver(bool onePerRiver) { m_OnePerRiver = onePerRiver; }

    // Linux XP2 RVA 0x2230eb0
    void District_XP2::SetIsPreventsDrought(bool preventsDrought) { m_PreventsDrought = preventsDrought; }

    // Linux XP2 RVA 0x2230ec0
    void District_XP2::SetIsPreventsFloods(bool preventsFloods) { m_PreventsFloods = preventsFloods; }

    // Linux XP2 RVA 0x21d5a40
    [[nodiscard]] bool District_XP2::IsCanal() const { return m_Canal; }

    // Linux XP2 RVA 0x285fe60
    [[nodiscard]] bool District_XP2::IsOnePerRiver() const { return m_OnePerRiver; }

    // Linux XP2 RVA 0x288c600
    [[nodiscard]] bool District_XP2::IsPreventsDrought() const { return m_PreventsDrought; }

    // Linux XP2 RVA 0x21d5720
    [[nodiscard]] bool District_XP2::IsPreventsFloods() const { return m_PreventsFloods; }

    // Linux XP2 RVA 0x2921af0
    [[nodiscard]] std::int32_t District_XP2::GetAttackRange() const { return m_AttackRange; }

    // Linux XP2 RVA 0x288c610
    [[nodiscard]] std::uint32_t District_XP2::GetDistrictTypeHash() const { return m_DistrictTypeHash; }

    // Linux XP2 RVA 0x21d6dd0
    [[nodiscard]] std::uint32_t District_XP2::GetTypeHash() const { return m_DistrictTypeHash; }

}
