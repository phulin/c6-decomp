#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class EmergencyAlliance_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EmergencyTypeHash;
    uint32 m_UITypeHash;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EmergencyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_UIBackgroundPrefix;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_UIType;
    bool m_Hostile : 1;
    bool m_NoCongress : 1;
    bool m_NoTarget : 1;
    GameCore::Definition::DiscussionReferenceCollection m_DiscussionCollectionReference;
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;
    GameCore::Definition::EmergencyScoreSourceReferenceCollection m_ScoreSources;
public:
    // XP2 declaration 0x2231550
    EmergencyAlliance_XP2() = default;
    // XP2 declaration 0x227b460
    // XP2 declaration 0x227b4b0
    EmergencyAlliance_XP2(const GameCore::Definition::EmergencyAlliance_XP2 &);
    EmergencyAlliance_XP2(GameCore::Definition::EmergencyAlliance_XP2 &&);
    GameCore::Definition::EmergencyAlliance_XP2 & operator=(const GameCore::Definition::EmergencyAlliance_XP2 &);
    GameCore::Definition::EmergencyAlliance_XP2 & operator=(GameCore::Definition::EmergencyAlliance_XP2 &&);
    // XP2 declaration 0x2290520
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22315e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c5de0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2053d00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bbf0
    const char * GetTypeName() const;
    const char * GetEmergencyType() const;
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6270
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21d5ad0
    bool IsHostile() const;
    // XP2 declaration 0x22315f0
    void SetIsHostile(bool hostile);
    // XP2 declaration 0x2938be0
    bool IsNoCongress() const;
    // XP2 declaration 0x2231600
    void SetIsNoCongress(bool noCongress);
    bool IsNoTarget() const;
    // XP2 declaration 0x2231610
    void SetIsNoTarget(bool noTarget);
    const char * GetUIBackgroundPrefix() const;
    // XP2 declaration 0x21f62f0
    void SetUIBackgroundPrefix(const char * uIBackgroundPrefix);
    const char * GetUIType() const;
    uint32 GetUITypeHash() const;
    // XP2 declaration 0x21f6350
    void SetUIType(const char * uIType);
    // XP2 declaration 0x203bb70
    const GameCore::Definition::DiscussionReferenceCollection & GetDiscussionCollectionReference() const;
    // XP2 declaration 0x22907a0
    void SetDiscussionCollectionReference(GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
    const GameCore::Definition::EmergencyAlliance * GetEmergencyReference() const;
    // XP2 declaration 0x2290860
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x206dde0
    const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GetScoreSources() const;
    // XP2 declaration 0x2290b50
    void SetScoreSources(GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
    // XP2 declaration 0x231bbc0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance_XP2; }

namespace GameCore::Definition {

class EmergencyAlliance_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f63d0
    static GameCore::Definition::EmergencyAlliance_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6560
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6570
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::EmergencyAlliance_XP2::GetTypeHash() const {
    return m_EmergencyTypeHash;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetIsHostile(bool hostile) {
    this->m_Hostile = hostile;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetIsNoCongress(bool noCongress) {
    this->m_NoCongress = noCongress;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetIsNoTarget(bool noTarget) {
    this->m_NoTarget = noTarget;
}
inline int32 GameCore::Definition::EmergencyAlliance_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyAlliance_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::EmergencyAlliance_XP2::IsNoCongress() const {
    return m_NoCongress;
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) { m_EmergencyReference = emergencyReference; }
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const DiscussionReferenceCollection & EmergencyAlliance_XP2::GetDiscussionCollectionReference() const {
    return m_DiscussionCollectionReference;
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::SetDiscussionCollectionReference(DiscussionReferenceCollection && discussionCollectionReference) {
    m_DiscussionCollectionReference = std::move(discussionCollectionReference);
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2::SetScoreSources(EmergencyScoreSourceReferenceCollection && scoreSources) {
    m_ScoreSources = std::move(scoreSources);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5ad0
inline bool EmergencyAlliance_XP2::IsHostile() const {
    return m_Hostile;
}

// Linux XP2 RVA 0x206dde0
inline const EmergencyScoreSourceReferenceCollection & EmergencyAlliance_XP2::GetScoreSources() const {
    return m_ScoreSources;
}

// Linux XP2 RVA 0x231bbf0
inline const char * EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f6580
void ResolveReferences_EmergencyAlliance_XP2DiscussionCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & emergencyAlliance_XP2, const GameCore::Definition::DiscussionCollection & discussionDefinitions);
// XP2 declaration 0x21f6590
void ResolveReferences_EmergencyAlliance_XP2EmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & emergencyAlliance_XP2, const GameCore::Definition::EmergencyAllianceCollection & emergencyAllianceDefinitions);
// XP2 declaration 0x21f65a0
void ResolveReferences_EmergencyAlliance_XP2ScoreSources(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAlliance_XP2Collection & emergencyAlliance_XP2, const GameCore::Definition::EmergencyScoreSourceCollection & emergencyScoreSourceDefinitions);

} // namespace GameCore::Definition
