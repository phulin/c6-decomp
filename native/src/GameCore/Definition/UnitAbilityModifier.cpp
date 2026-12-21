#include "String/BasicT.inl"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2275470
void GameCore::Definition::UnitAbilityModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2312570
void GameCore::Definition::UnitAbilityModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2324a40
int32 GameCore::Definition::UnitAbilityModifier::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dfbf0
const char * UnitAbilityModifier::GetModifierId() const {
    return m_ModifierId.c_str();
}

// Linux XP2 RVA 0x221c420
void UnitAbilityModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x221c440
void UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
    } else {
        m_UnitAbilityType.Empty();
    }
}

// Linux XP2 RVA 0x231eec0
void UnitAbilityModifier::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2275410
UnitAbilityModifier::UnitAbilityModifier() = default;

// Linux XP2 RVA 0x22814e0
// Linux XP2 RVA 0x2281510
UnitAbilityModifier::~UnitAbilityModifier() = default;

} // namespace GameCore::Definition
