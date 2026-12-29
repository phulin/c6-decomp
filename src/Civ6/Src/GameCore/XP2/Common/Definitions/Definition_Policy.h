#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class GovernmentSlot; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Policy final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PolicyTypeHash;
    ::String::Basic m_GovernmentSlotType;
    ::String::Basic m_Name;
    ::String::Basic m_PolicyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    bool m_ExplicitUnlock : 1;
    GameCore::Optional<bool> m_RequiresGovernmentUnlock;
    GameCore::Definition::PolicyModifierReferenceCollection m_PolicyModifiers;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::GovernmentSlot * m_SlotReference;
public:
    // XP2 declaration 0x2241660
    Policy() = default;
    // XP2 declaration 0x227e890
    // XP2 declaration 0x227e8f0
    Policy(const GameCore::Definition::Policy &);
    Policy(GameCore::Definition::Policy &&);
    GameCore::Definition::Policy & operator=(const GameCore::Definition::Policy &);
    GameCore::Definition::Policy & operator=(GameCore::Definition::Policy &&);
    // XP2 declaration 0x210c7d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241750
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20364d0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ef820
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2036890
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d480
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x2205320
    void SetDescription(const char * description);
    // XP2 declaration 0x2a80e50
    bool IsExplicitUnlock() const;
    // XP2 declaration 0x2241760
    void SetIsExplicitUnlock(bool explicitUnlock);
    // XP2 declaration 0x2849c90
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x2205380
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x295ba60
    const char * GetName() const;
    // XP2 declaration 0x22053a0
    void SetName(const char * name);
    // XP2 declaration 0x203b140
    const char * GetPolicyType() const;
    // XP2 declaration 0x21d5fb0
    uint32 GetPolicyTypeHash() const;
    // XP2 declaration 0x22053c0
    void SetPolicyType(const char * policyType);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2205400
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2205460
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2a80e60
    GameCore::Optional<bool> IsRequiresGovernmentUnlock() const;
    // XP2 declaration 0x2241770
    void SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock);
    const GameCore::Definition::PolicyModifierReferenceCollection & GetPolicyModifiers() const;
    // XP2 declaration 0x229aa20
    void SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
    // XP2 declaration 0x20368f0
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x229aae0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x26ae220
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x229ab10
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2036800
    const GameCore::Definition::GovernmentSlot * GetSlotReference() const;
    // XP2 declaration 0x229ab40
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x231d450
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Policy; }

namespace GameCore::Definition {

class PolicyCollectionBuilder {
public:
    // XP2 declaration 0x22054c0
    static GameCore::Definition::Policy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22056d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22056e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

// Linux XP2 RVA 0x21d5fb0
inline uint32 GameCore::Definition::Policy::GetPolicyTypeHash() const {
    return m_PolicyTypeHash;
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22056f0
void ResolveReferences_PolicyPolicyModifiers(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & policy, const GameCore::Definition::PolicyModifierCollection & policyModifierDefinitions);
// XP2 declaration 0x2205700
void ResolveReferences_PolicyPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & policy, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2205710
void ResolveReferences_PolicyPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & policy, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2205720
void ResolveReferences_PolicySlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & policy, const GameCore::Definition::GovernmentSlotCollection & governmentSlotDefinitions);

} // namespace GameCore::Definition
