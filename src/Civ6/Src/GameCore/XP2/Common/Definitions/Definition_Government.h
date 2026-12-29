#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Policy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Government final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentTypeHash;
    int32 m_InfluencePointsPerTurn;
    int32 m_InfluencePointsThreshold;
    int32 m_InfluenceTokensPerThreshold;
    int32 m_OtherGovernmentIntolerance;
    ::String::Basic m_AccumulatedBonusDesc;
    ::String::Basic m_AccumulatedBonusShortDesc;
    ::String::Basic m_BonusType;
    ::String::Basic m_GovernmentType;
    ::String::Basic m_InherentBonusDesc;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PolicyToUnlock;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Tier;
    GameCore::Definition::Government_SlotCountReferenceCollection m_GovernmentSlotsReference;
    const GameCore::Definition::Policy * m_PolicyToUnlockReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    GameCore::Definition::StartingGovernmentReferenceCollection m_StartingGovernmentCollection;
public:
    // XP2 declaration 0x2235cf0
    Government() = default;
    // XP2 declaration 0x227c4d0
    // XP2 declaration 0x227c560
    Government(const GameCore::Definition::Government &);
    Government(GameCore::Definition::Government &&);
    GameCore::Definition::Government & operator=(const GameCore::Definition::Government &);
    GameCore::Definition::Government & operator=(GameCore::Definition::Government &&);
    // XP2 declaration 0x22884e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235e50
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2036410
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d14d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203c740
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c330
    const char * GetTypeName() const;
    const char * GetAccumulatedBonusDesc() const;
    // XP2 declaration 0x21fa980
    void SetAccumulatedBonusDesc(const char * accumulatedBonusDesc);
    const char * GetAccumulatedBonusShortDesc() const;
    // XP2 declaration 0x21fa9a0
    void SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc);
    const char * GetBonusType() const;
    // XP2 declaration 0x21fa9c0
    void SetBonusType(const char * bonusType);
    // XP2 declaration 0x203afb0
    const char * GetGovernmentType() const;
    // XP2 declaration 0x2a80f70
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fa9e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2b25a40
    int32 GetInfluencePointsPerTurn() const;
    // XP2 declaration 0x2235e60
    void SetInfluencePointsPerTurn(int32 influencePointsPerTurn);
    // XP2 declaration 0x2b25a50
    int32 GetInfluencePointsThreshold() const;
    // XP2 declaration 0x2235e70
    void SetInfluencePointsThreshold(int32 influencePointsThreshold);
    // XP2 declaration 0x2b25ac0
    int32 GetInfluenceTokensPerThreshold() const;
    // XP2 declaration 0x2235e80
    void SetInfluenceTokensPerThreshold(int32 influenceTokensPerThreshold);
    const char * GetInherentBonusDesc() const;
    // XP2 declaration 0x21faa20
    void SetInherentBonusDesc(const char * inherentBonusDesc);
    // XP2 declaration 0x2645860
    const char * GetName() const;
    // XP2 declaration 0x21faa40
    void SetName(const char * name);
    // XP2 declaration 0x24238f0
    int32 GetOtherGovernmentIntolerance() const;
    // XP2 declaration 0x2235e90
    void SetOtherGovernmentIntolerance(int32 otherGovernmentIntolerance);
    const char * GetPolicyToUnlock() const;
    // XP2 declaration 0x21faa60
    void SetPolicyToUnlock(const char * policyToUnlock);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21faac0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2849cb0
    const char * GetTier() const;
    // XP2 declaration 0x21fab20
    void SetTier(const char * tier);
    // XP2 declaration 0x21d5b70
    const GameCore::Definition::Government_SlotCountReferenceCollection & GetGovernmentSlotsReference() const;
    // XP2 declaration 0x2294ca0
    void SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
    // XP2 declaration 0x2a80ee0
    const GameCore::Definition::Policy * GetPolicyToUnlockReference() const;
    // XP2 declaration 0x2294d60
    void SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference);
    // XP2 declaration 0x2a80f80
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2294d90
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    const GameCore::Definition::StartingGovernmentReferenceCollection & GetStartingGovernmentCollection() const;
    // XP2 declaration 0x2294dc0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x231c300
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government; }

namespace GameCore::Definition {

class GovernmentCollectionBuilder {
public:
    // XP2 declaration 0x21fab80
    static GameCore::Definition::Government * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fadf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fae00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void Government::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Government::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Government::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline uint32 Government::GetCollectionIndex() const {
    return m_CollectionIndex;
}
}
namespace GameCore::Definition {
inline void Government::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Government::GetTypeHash() const {
    return m_GovernmentTypeHash;
}
}
namespace GameCore::Definition {
inline const char * Government::GetTypeName() const {
    return m_GovernmentType.c_str();
}
}

namespace GameCore::Definition {
inline const char * Government::GetGovernmentType() const {
    return m_GovernmentType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 Government::GetGovernmentTypeHash() const {
    return m_GovernmentTypeHash;
}
}

namespace GameCore::Definition {
inline int32 Government::GetInfluencePointsPerTurn() const {
    return m_InfluencePointsPerTurn;
}
}
namespace GameCore::Definition {
inline void Government::SetInfluencePointsPerTurn(int32 influencePointsPerTurn) {
    m_InfluencePointsPerTurn = influencePointsPerTurn;
}
}
namespace GameCore::Definition {
inline int32 Government::GetInfluencePointsThreshold() const {
    return m_InfluencePointsThreshold;
}
}
namespace GameCore::Definition {
inline void Government::SetInfluencePointsThreshold(int32 influencePointsThreshold) {
    m_InfluencePointsThreshold = influencePointsThreshold;
}
}
namespace GameCore::Definition {
inline int32 Government::GetInfluenceTokensPerThreshold() const {
    return m_InfluenceTokensPerThreshold;
}
}
namespace GameCore::Definition {
inline void Government::SetInfluenceTokensPerThreshold(int32 influenceTokensPerThreshold) {
    m_InfluenceTokensPerThreshold = influenceTokensPerThreshold;
}
}

namespace GameCore::Definition {
inline const char * Government::GetName() const {
    return m_Name.c_str();
}
}

namespace GameCore::Definition {
inline int32 Government::GetOtherGovernmentIntolerance() const {
    return m_OtherGovernmentIntolerance;
}
}
namespace GameCore::Definition {
inline void Government::SetOtherGovernmentIntolerance(int32 otherGovernmentIntolerance) {
    m_OtherGovernmentIntolerance = otherGovernmentIntolerance;
}
}
namespace GameCore::Definition {
inline const char * Government::GetTier() const {
    return m_Tier.IsValid() ? m_Tier.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const Government_SlotCountReferenceCollection & Government::GetGovernmentSlotsReference() const {
    return m_GovernmentSlotsReference;
}
}
namespace GameCore::Definition {
inline void Government::SetGovernmentSlotsReference(Government_SlotCountReferenceCollection && governmentSlotsReference) {
    m_GovernmentSlotsReference = std::move(governmentSlotsReference);
}
}
namespace GameCore::Definition {
inline const Policy * Government::GetPolicyToUnlockReference() const {
    return m_PolicyToUnlockReference;
}
}
namespace GameCore::Definition {
inline void Government::SetPolicyToUnlockReference(const Policy * policyToUnlockReference) {
    m_PolicyToUnlockReference = policyToUnlockReference;
}
}
namespace GameCore::Definition {
inline const Civic * Government::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Government::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Government::SetStartingGovernmentCollection(StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    m_StartingGovernmentCollection = std::move(startingGovernmentCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fae10
void ResolveReferences_GovernmentGovernmentSlotsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & government, const GameCore::Definition::Government_SlotCountCollection & government_SlotCountDefinitions);
// XP2 declaration 0x21fae20
void ResolveReferences_GovernmentPolicyToUnlockReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & government, const GameCore::Definition::PolicyCollection & policyDefinitions);
// XP2 declaration 0x21fae30
void ResolveReferences_GovernmentPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & government, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21fae40
void ResolveReferences_GovernmentStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & government, const GameCore::Definition::StartingGovernmentCollection & startingGovernmentDefinitions);

} // namespace GameCore::Definition
