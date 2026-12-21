#include "String/BasicT.inl"
#include "GameCore/Definition/District_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d5720
bool GameCore::Definition::District_XP2::IsPreventsFloods() const {
    return m_PreventsFloods;
}

// Linux XP2 RVA 0x21d5a40
bool GameCore::Definition::District_XP2::IsCanal() const {
    return m_Canal;
}

// Linux XP2 RVA 0x21d6dd0
uint32 GameCore::Definition::District_XP2::GetTypeHash() const {
    return m_DistrictTypeHash;
}

// Linux XP2 RVA 0x2230e70
void GameCore::Definition::District_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2230e80
void GameCore::Definition::District_XP2::SetAttackRange(int32 attackRange) {
    this->m_AttackRange = attackRange;
}

// Linux XP2 RVA 0x2230e90
void GameCore::Definition::District_XP2::SetIsCanal(bool canal) {
    this->m_Canal = canal;
}

// Linux XP2 RVA 0x2230ea0
void GameCore::Definition::District_XP2::SetIsOnePerRiver(bool onePerRiver) {
    this->m_OnePerRiver = onePerRiver;
}

// Linux XP2 RVA 0x2230eb0
void GameCore::Definition::District_XP2::SetIsPreventsDrought(bool preventsDrought) {
    this->m_PreventsDrought = preventsDrought;
}

// Linux XP2 RVA 0x2230ec0
void GameCore::Definition::District_XP2::SetIsPreventsFloods(bool preventsFloods) {
    this->m_PreventsFloods = preventsFloods;
}

// Linux XP2 RVA 0x22c4570
void GameCore::Definition::District_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285fe60
bool GameCore::Definition::District_XP2::IsOnePerRiver() const {
    return m_OnePerRiver;
}

// Linux XP2 RVA 0x288c600
bool GameCore::Definition::District_XP2::IsPreventsDrought() const {
    return m_PreventsDrought;
}

// Linux XP2 RVA 0x288c610
uint32 GameCore::Definition::District_XP2::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}

// Linux XP2 RVA 0x2921af0
int32 GameCore::Definition::District_XP2::GetAttackRange() const {
    return m_AttackRange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5be0
void District_XP2::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bb00
void District_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bb30
const char * District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}

// Linux XP2 RVA 0x2230e30
District_XP2::District_XP2() = default;

// Linux XP2 RVA 0x227b2d0
// Linux XP2 RVA 0x227b300
District_XP2::~District_XP2() = default;

} // namespace GameCore::Definition
