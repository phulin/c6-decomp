#include "GameCore/Definition/UnitAbilityModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dfbf0
const char* UnitAbilityModifier::GetModifierId() const {
    return m_ModifierId.c_str();
}

// Linux XP2 RVA 0x221c420
void UnitAbilityModifier::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x221c440
void UnitAbilityModifier::SetUnitAbilityType(const char* unitAbilityType) {
    m_UnitAbilityType = unitAbilityType ? unitAbilityType : "";
}

// Linux XP2 RVA 0x2275410
UnitAbilityModifier::UnitAbilityModifier() = default;

// Linux XP2 RVA 0x22814e0
// Linux XP2 RVA 0x2281510
UnitAbilityModifier::~UnitAbilityModifier() = default;

// Linux XP2 RVA 0x231eec0
void UnitAbilityModifier::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2324a40
    [[nodiscard]] std::int32_t UnitAbilityModifier::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2275470
    void UnitAbilityModifier::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2312570
    void UnitAbilityModifier::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
