#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/UnitAbility.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20e3340
uint32 GameCore::Definition::UnitAbility::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22752a0
void GameCore::Definition::UnitAbility::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22752b0
void GameCore::Definition::UnitAbility::SetIsInactive(bool inactive) {
    this->m_Inactive = inactive;
}

// Linux XP2 RVA 0x22752c0
void GameCore::Definition::UnitAbility::SetIsPermanent(bool permanent) {
    this->m_Permanent = permanent;
}

// Linux XP2 RVA 0x22752d0
void GameCore::Definition::UnitAbility::SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) {
    this->m_ShowFloatTextWhenEarned = showFloatTextWhenEarned;
}

// Linux XP2 RVA 0x2311d60
void GameCore::Definition::UnitAbility::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2312290
uint32 GameCore::Definition::UnitAbility::GetTypeHash() const {
    return m_UnitAbilityTypeHash;
}

// Linux XP2 RVA 0x23249a0
int32 GameCore::Definition::UnitAbility::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2c2c5e0
bool GameCore::Definition::UnitAbility::IsInactive() const {
    return m_Inactive;
}

// Linux XP2 RVA 0x2d81980
bool GameCore::Definition::UnitAbility::IsPermanent() const {
    return m_Permanent;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3330
const char * UnitAbility::GetTypeName() const { return m_UnitAbilityType.c_str(); }

// Linux XP2 RVA 0x221c1a0
void UnitAbility::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221c200
void UnitAbility::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221c260
void UnitAbility::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
        m_UnitAbilityTypeHash = GameCore::Utilities::MakeHash(unitAbilityType);
    } else {
        m_UnitAbilityType.Empty();
        m_UnitAbilityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ee70
void UnitAbility::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x242f970
const char * UnitAbility::GetUnitAbilityType() const { return m_UnitAbilityType.c_str(); }

// Linux XP2 RVA 0x295b9e0
const char * UnitAbility::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2275210
UnitAbility::UnitAbility() = default;

// Linux XP2 RVA 0x2281450
// Linux XP2 RVA 0x2281490
UnitAbility::~UnitAbility() = default;

// Linux XP2 RVA 0x20dfbb0
const UnitAbilityModifierReferenceCollection & UnitAbility::GetUnitAbilityModifierCollection() const {
    return m_UnitAbilityModifierCollection;
}

// Linux XP2 RVA 0x2324c80
void UnitAbility::SetUnitAbilityModifierCollection(UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    m_UnitAbilityModifierCollection = std::move(unitAbilityModifierCollection);
}

} // namespace GameCore::Definition
