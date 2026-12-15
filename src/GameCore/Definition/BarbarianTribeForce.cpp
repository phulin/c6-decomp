#include "GameCore/Definition/BarbarianTribeForce.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9f70
void BarbarianTribeForce::SetAttackForceType(const char* attackForceType) {
    m_AttackForceType = attackForceType ? attackForceType : "";
}

// Linux XP2 RVA 0x21e9f90
void BarbarianTribeForce::SetSpecificTribeType(const char* specificTribeType) {
    if (specificTribeType) m_SpecificTribeType = specificTribeType;
    else m_SpecificTribeType.reset();
}

// Linux XP2 RVA 0x21e9ff0
void BarbarianTribeForce::SetTribeType(const char* tribeType) {
    if (tribeType) m_TribeType = tribeType;
    else m_TribeType.reset();
}

// Linux XP2 RVA 0x22224e0
BarbarianTribeForce::BarbarianTribeForce() = default;

// Linux XP2 RVA 0x22788c0
// Linux XP2 RVA 0x2278900
BarbarianTribeForce::~BarbarianTribeForce() = default;

// Linux XP2 RVA 0x231ae10
void BarbarianTribeForce::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2222560
    void BarbarianTribeForce::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ada30
    void BarbarianTribeForce::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
