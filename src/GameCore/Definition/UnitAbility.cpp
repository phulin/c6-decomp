#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c1a0
void UnitAbility::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221c200
void UnitAbility::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221c260
void UnitAbility::SetUnitAbilityType(const char* unitAbilityType) {
    m_UnitAbilityType = unitAbilityType ? unitAbilityType : "";
    m_UnitAbilityTypeHash = unitAbilityType ? GameCore::Utilities::MakeHash(unitAbilityType) : 0;
}

// Linux XP2 RVA 0x2275210
UnitAbility::UnitAbility() = default;

// Linux XP2 RVA 0x2281450
// Linux XP2 RVA 0x2281490
UnitAbility::~UnitAbility() = default;

// Linux XP2 RVA 0x231ee70
void UnitAbility::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295b9e0
const char* UnitAbility::GetName() const {
    return m_Name ? m_Name->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23249a0
    [[nodiscard]] std::int32_t UnitAbility::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22752a0
    void UnitAbility::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2311d60
    void UnitAbility::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22752b0
    void UnitAbility::SetIsInactive(bool inactive) { m_Inactive = inactive; }

    // Linux XP2 RVA 0x22752c0
    void UnitAbility::SetIsPermanent(bool permanent) { m_Permanent = permanent; }

    // Linux XP2 RVA 0x22752d0
    void UnitAbility::SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) { m_ShowFloatTextWhenEarned = showFloatTextWhenEarned; }

    // Linux XP2 RVA 0x20dfbb0
    [[nodiscard]] const UnitAbilityModifierReferenceCollection& UnitAbility::GetUnitAbilityModifierCollection() const { return m_UnitAbilityModifierCollection; }

    // Linux XP2 RVA 0x2324c80
    void UnitAbility::SetUnitAbilityModifierCollection(UnitAbilityModifierReferenceCollection&& unitAbilityModifierCollection) { m_UnitAbilityModifierCollection = std::move(unitAbilityModifierCollection); }

    // Linux XP2 RVA 0x20e3330
    [[nodiscard]] const char* UnitAbility::GetTypeName() const { return m_UnitAbilityType.c_str(); }

    // Linux XP2 RVA 0x242f970
    [[nodiscard]] const char* UnitAbility::GetUnitAbilityType() const { return m_UnitAbilityType.c_str(); }

    // Linux XP2 RVA 0x2c2c5e0
    [[nodiscard]] bool UnitAbility::IsInactive() const { return m_Inactive; }

    // Linux XP2 RVA 0x2d81980
    [[nodiscard]] bool UnitAbility::IsPermanent() const { return m_Permanent; }

    // Linux XP2 RVA 0x20e3340
    [[nodiscard]] std::uint32_t UnitAbility::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2312290
    [[nodiscard]] std::uint32_t UnitAbility::GetTypeHash() const { return m_UnitAbilityTypeHash; }

}
