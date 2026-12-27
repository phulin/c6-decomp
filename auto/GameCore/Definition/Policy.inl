#pragma once
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Policy::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::Policy::GetTypeHash() const {
    return m_PolicyTypeHash;
}
inline int32 GameCore::Definition::Policy::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Policy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Policy::SetIsExplicitUnlock(bool explicitUnlock) {
    this->m_ExplicitUnlock = explicitUnlock;
}
inline void GameCore::Definition::Policy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Policy::IsExplicitUnlock() const {
    return m_ExplicitUnlock;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GovernmentSlot * Policy::GetSlotReference() const { return m_SlotReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Policy::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
inline const char * Policy::GetPolicyType() const { return m_PolicyType.c_str(); }
}
namespace GameCore::Definition {
inline void Policy::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) m_GovernmentSlotType = governmentSlotType;
    else m_GovernmentSlotType.Empty();
}
}
namespace GameCore::Definition {
inline void Policy::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Policy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Policy::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Policy::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Policy::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) { m_SlotReference = slotReference; }
}
namespace GameCore::Definition {
inline void Policy::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Policy::GetTypeName() const { return m_PolicyType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Policy::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const char * Policy::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Policy::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline Policy::~Policy() = default;
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> Policy::IsRequiresGovernmentUnlock() const {
    return m_RequiresGovernmentUnlock;
}
}
namespace GameCore::Definition {
inline void Policy::SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock) {
    m_RequiresGovernmentUnlock = requiresGovernmentUnlock;
}
}
namespace GameCore::Definition {
inline void Policy::SetPolicyModifiers(PolicyModifierReferenceCollection && policyModifiers) {
    m_PolicyModifiers = std::move(policyModifiers);
}
}
