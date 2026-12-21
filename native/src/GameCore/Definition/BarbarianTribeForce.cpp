#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2222560
void GameCore::Definition::BarbarianTribeForce::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22ada30
void GameCore::Definition::BarbarianTribeForce::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9f70
void BarbarianTribeForce::SetAttackForceType(const char * attackForceType) {
    if (attackForceType) {
        m_AttackForceType = attackForceType;
    } else {
        m_AttackForceType.Empty();
    }
}

// Linux XP2 RVA 0x21e9f90
void BarbarianTribeForce::SetSpecificTribeType(const char * specificTribeType) {
    if (specificTribeType) m_SpecificTribeType = specificTribeType;
    else m_SpecificTribeType.Clear();
}

// Linux XP2 RVA 0x21e9ff0
void BarbarianTribeForce::SetTribeType(const char * tribeType) {
    if (tribeType) m_TribeType = tribeType;
    else m_TribeType.Clear();
}

// Linux XP2 RVA 0x231ae10
void BarbarianTribeForce::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22224e0
BarbarianTribeForce::BarbarianTribeForce() = default;

// Linux XP2 RVA 0x22788c0
// Linux XP2 RVA 0x2278900
BarbarianTribeForce::~BarbarianTribeForce() = default;

} // namespace GameCore::Definition
